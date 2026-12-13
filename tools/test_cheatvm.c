// Host unit tests for runtime/cheatvm.c (compiled with -DCHEATVM_TEST under ASan/UBSan).
#define CHEATVM_TEST
#include "cheatvm.c"

#include <assert.h>

typedef struct {
    uint8_t main_mem[0x03000000];
    uint8_t heap_mem[0x10000];
    uint8_t alias_mem[0x10000];
    int code_writes;
    uint64_t write_log[64];
    int nlog;
} TestMem;

static TestMem *g_tm;

static bool test_ok(void *u, uint64_t a, uint64_t n, bool write) {
    TestMem *m = (TestMem *)u;
    uint64_t mb = (uint64_t)(uintptr_t)m->main_mem;
    uint64_t hb = (uint64_t)(uintptr_t)m->heap_mem;
    uint64_t ab = (uint64_t)(uintptr_t)m->alias_mem;
    if (a >= mb && a + n <= mb + sizeof m->main_mem) return !write;
    if (a >= hb && a + n <= hb + sizeof m->heap_mem) return true;
    if (a >= ab && a + n <= ab + sizeof m->alias_mem) return true;
    return false;
}

static bool test_code_write(void *u, int cheat_idx, uint64_t addr, int width, uint64_t val, bool is_text) {
    (void)cheat_idx;
    (void)is_text;
    TestMem *m = (TestMem *)u;
    m->code_writes++;
    if (m->nlog < 64) m->write_log[m->nlog++] = addr - (uint64_t)(uintptr_t)m->main_mem;
    memcpy((void *)(uintptr_t)addr, &val, (size_t)width);
    return true;
}

static CheatHost make_host(TestMem *m, uint64_t keys) {
    uint64_t mb = (uint64_t)(uintptr_t)m->main_mem;
    return (CheatHost){
        mb,
        (uint64_t)(uintptr_t)m->heap_mem,
        (uint64_t)(uintptr_t)m->alias_mem,
        keys,
        mb + 0x02C00000,
        mb + 0x02E00000,
        m,
        test_ok,
        test_code_write,
    };
}

static uint32_t rd32(const uint8_t *buf, size_t off) {
    uint32_t v;
    memcpy(&v, buf + off, 4);
    return v;
}

static void wr32(uint8_t *buf, size_t off, uint32_t v) {
    memcpy(buf + off, &v, 4);
}

int main(int argc, char **argv) {
    g_tm = calloc(1, sizeof *g_tm);
    assert(g_tm != NULL);

    // 1. Test hook collision binary search
    assert(cheatvm_is_hook_addr(0x005848A8, 4));
    assert(cheatvm_is_hook_addr(0x023BEB94, 4));
    assert(cheatvm_is_hook_addr(0x005848A6, 4));
    assert(!cheatvm_is_hook_addr(0x004407D0, 4));
    assert(!cheatvm_is_hook_addr(0x02BB9FEC, 4));

    // 2. Test parser: sections, PUA icon sanitization, [恢復代碼] skip, 040A/080A, pointer chains, key conditions
    const char *sample =
        "[The Legend of Zelda: Tears of the Kingdom V1.4.3]\n"
        "[恢復代碼]\n"
        "040A0000 004407D0 F9400008\n"
        "[--SectionStart:林克相關--]\n"
        "20000000\n"
        "[無限生命]\n"
        "080A0000 02BB9FF8 176219F6 F9400008\n"
        "040A0000 004407D0 149DE607\n"
        "[--SectionEnd:林克相關--]\n"
        "20000001\n"
        "[時間倒轉(\xEE\x83\xA6+R3Left)]\n"
        "80100100\n"
        "040A0000 0068C15C 1E37D009\n"
        "21000000\n"
        "040A0000 0068C15C BD403E69\n"
        "20000000\n"
        "[月跳]\n"
        "580F0000 02D00000\n"
        "780F0000 00000010\n"
        "640F0000 00000000 41200000\n"
        "[HookCollision]\n"
        "040A0000 005848A8 D503201F\n";

    int n = cheatvm_parse(sample, strlen(sample));
    assert(n == 4);
    assert(!strcmp(cheatvm_section(0), "林克相關"));
    assert(!strcmp(cheatvm_name(1), "時間倒轉([ZL]+R3Left)"));

    // Seed original instructions and pointer chain
    wr32(g_tm->main_mem, 0x004407D0, 0xF9400008);
    wr32(g_tm->main_mem, 0x0068C15C, 0xBD403E69);
    wr32(g_tm->main_mem, 0x005848A8, 0x1E201000);
    uint64_t ptr = (uint64_t)(uintptr_t)(g_tm->heap_mem + 0x100);
    memcpy(g_tm->main_mem + 0x02D00000, &ptr, 8);

    // Enable [無限生命] and verify 080A0000 lo32/hi32 order & reverse-order auto-restore
    cheatvm_set(0, true);
    CheatHost h = make_host(g_tm, 0);
    cheatvm_tick(&h);
    assert(rd32(g_tm->main_mem, 0x02BB9FF8) == 0xF9400008);
    assert(rd32(g_tm->main_mem, 0x02BB9FFC) == 0x176219F6);
    assert(rd32(g_tm->main_mem, 0x004407D0) == 0x149DE607);

    // Toggle OFF -> must restore 0x004407D0 BEFORE 0x02BB9FFC..0x02BB9FF8 (reverse order)
    g_tm->nlog = 0;
    cheatvm_set(0, false);
    cheatvm_tick(&h);
    assert(rd32(g_tm->main_mem, 0x004407D0) == 0xF9400008);
    assert(rd32(g_tm->main_mem, 0x02BB9FF8) == 0);
    assert(rd32(g_tm->main_mem, 0x02BB9FFC) == 0);
    assert(g_tm->nlog == 3 && g_tm->write_log[0] == 0x004407D0);

    // Test ZL+R3Left key bit (bit 8 = ZL, bit 20 = R3Left -> 0x00100100)
    cheatvm_set(1, true);
    cheatvm_tick(&h);
    assert(rd32(g_tm->main_mem, 0x0068C15C) == 0xBD403E69);
    h.keys = (1ull << 8) | (1ull << 20);
    cheatvm_tick(&h);
    assert(rd32(g_tm->main_mem, 0x0068C15C) == 0x1E37D009);
    cheatvm_set(1, false);
    cheatvm_tick(&h);
    assert(rd32(g_tm->main_mem, 0x0068C15C) == 0xBD403E69);

    // Test pointer chain write to heap+0x110
    cheatvm_set(2, true);
    cheatvm_tick(&h);
    assert(rd32(g_tm->heap_mem, 0x110) == 0x41200000);

    // Test hook collision rejection (must NOT overwrite 0x005848A8)
    cheatvm_set(3, true);
    cheatvm_tick(&h);
    assert(rd32(g_tm->main_mem, 0x005848A8) == 0x1E201000);

    // Optional: parse an external .txt file passed via CLI
    if (argc > 1) {
        FILE *f = fopen(argv[1], "rb");
        assert(f != NULL);
        fseek(f, 0, SEEK_END);
        long sz = ftell(f);
        fseek(f, 0, SEEK_SET);
        char *buf = malloc((size_t)sz + 1);
        size_t got = fread(buf, 1, (size_t)sz, f);
        fclose(f);
        buf[got] = 0;
        int cnt = cheatvm_parse(buf, got);
        assert(cnt > 0);
        free(buf);
        printf("[test_cheatvm] parsed %s: %d entries\n", argv[1], cnt);
    }

    cheatvm_unload();
    free(g_tm);
    printf("[test_cheatvm] ALL TESTS PASSED!\n");
    return 0;
}
