**Beta 0.5.1.** Sombras sem **anéis na grama** e sem os **quadrados escuros**, **ícones de armas fundidas** que não ficam mais vazios, os **controles de toque** certos sem o minimapa, e várias correções para **Mali**.

> **Nenhum arquivo do jogo vem junto.** Você precisa do seu próprio dump de *Tears of the Kingdom* com a atualização **1.4.3** aplicada (`exefs` e `romfs`, ou o `romfs` como um único `romfs.bin`).

Atualiza por cima das versões anteriores sem apagar os saves. **Não desinstale o app antes**: isso apaga os saves.

## O que mudou

- **Anéis na grama e quadrados de sombra:** vinham da escala da cena, calculada pelo valor nominal e não pelo tamanho real da imagem. No POCO F7 Ultra, os anéis e a grama manchada sumiram na colina do save de 100%, em 16:9 e 20:9; na Ilha do Céu os quadrados apareceram em 2 de 2 rodadas sem a correção e em 0 de 2 com ela.
- **Ícones de armas fundidas** (#67, #76, #78): o ícone é desenhado uma vez só, e esse desenho era pulado enquanto o shader era montado. Agora ele espera. No POCO, com os caches vazios: em branco em 2 de 2 rodadas sem a correção, desenhado em 2 de 2 com ela.
- **Controles de toque sem o minimapa** (#62): os corações também contam como sinal de que se está jogando. Testado simulando a falta do minimapa; não com o HUD Pro.
- **Adreno:** a conferência das texturas lineares que a #100 tornou completa em todas as GPUs agora é assim só na Mali. No POCO, alternando na mesma rodada, duas rodadas sem teto de fps: 65,3 e 63,0 fps com ela, 70,2 e 67,2 sem. A 0.5.0 não tinha essa perda; a build de teste para Mali tinha.
- **Mali** (a #100 do never-stock, com o heap do jogo importado onde o driver deixa, e mais):
  - O que os shaders gravam volta para a memória do jogo palavra por palavra. Antes, um bloco inteiro de 256 bytes era descartado se a CPU tivesse escrito outra palavra dele.
  - Esses resultados chegam antes de o jogo ser avisado de que a GPU terminou.
  - A lista de regiões de memória que os shaders usam tem 32 vagas (eram 16, e elas se empurravam para fora: até 2.189 recargas numa sessão).
  - Uma barreira de memória no fim de cada envio e uma corrida corrigida na invalidação do cache da memória importada.
  - Os loops de shader têm um limite de voltas, e o log mostra as operações que a GPU não terminou quando ela trava.
- **Uma constante de shader com endereço fora da memória do jogo** é lida como vazia (do Savage Wind Recomp).

**Não testado num celular Mali:** todas as mudanças de Mali. As do modo de cópias rodaram no POCO simulando Mali, sem erros e com a imagem normal (25-30 fps na Ilha do Céu). A Ultrahand que não pega objetos (#97, #101, #121, #123) pode melhorar com elas, mas não foi reproduzida aqui. Os travamentos da GPU (#90, #119, #123) e os crashes (#88, #126) seguem abertos: mande o log.

Não testado: os quadrados de sombra em Akkala.

**Licença:** com a geração de quadros, este APK é distribuído sob a **GPL-3.0-or-later** (a pasta `runtime/nvn/vulkan/lsfg/` vem do Swap2-Native/Eden). O resto do código continua MIT. Veja `NOTICE.md`.

> Como o LAS Recomp, este projeto é feito quase todo com IA (Claude, da Anthropic, pelo Claude Code), dirigido, testado e revisado por uma pessoa.

---

**Beta 0.5.1.** Shadows without **rings on grass** and without the **dark squares**, **fused weapon icons** that no longer stay empty, the right **touch controls** without the minimap, and several fixes for **Mali**.

> **No game files are included.** You need your own dump of *Tears of the Kingdom* with update **1.4.3** applied (`exefs` and `romfs`, or the `romfs` as a single `romfs.bin`).

Installs over earlier versions and keeps your saves. **Don't uninstall the app first**: that deletes the saves.

## What changed

- **Rings on grass and shadow squares:** they came from the scene scale, taken from the nominal value instead of the image's real size. On the POCO F7 Ultra the rings and the speckled grass are gone on the 100% save's hill, in 16:9 and 20:9; on the Sky Island the squares showed in 2 of 2 runs without the fix and in 0 of 2 with it.
- **Fused weapon icons** (#67, #76, #78): the icon is drawn only once, and that draw was skipped while its shader was being built. It waits now. On the POCO with empty caches: blank in 2 of 2 runs without the fix, drawn in 2 of 2 with it.
- **Touch controls without the minimap** (#62): the hearts count as a sign of playing too. Tested by simulating the missing minimap; not with the Pro HUD.
- **Adreno:** the full check of linear textures that #100 turned on for every GPU is now for Mali only. On the POCO, alternating within one run, two uncapped runs: 65.3 and 63.0 fps with it, 70.2 and 67.2 without. 0.5.0 never had that loss; the Mali test build did.
- **Mali** (never-stock's #100, with the game's heap imported where the driver allows it, and more):
  - What shaders store goes back to the game's memory word by word. Before, a whole 256-byte block was dropped if the CPU had written another word of it.
  - Those results arrive before the game is told the GPU is done.
  - The list of memory regions shaders use has 32 entries (it had 16, and they pushed each other out: up to 2,189 reloads in one session).
  - A memory barrier at the end of each submission, and a race fixed in the cache invalidation of imported memory.
  - Shader loops have a limit, and the log shows the operations the GPU hadn't finished when it hangs.
- **A shader constant at an address outside the game's memory** reads as empty (from Savage Wind Recomp).

**Not tested on a Mali phone:** all the Mali changes. The copy mode ones ran on the POCO simulating Mali, with no errors and a normal picture (25-30 fps on the Sky Island). Ultrahand not grabbing objects (#97, #101, #121, #123) may improve with them, but it wasn't reproduced here. The GPU hangs (#90, #119, #123) and the crashes (#88, #126) stay open: please send the log.

Not tested: the shadow squares in Akkala.

**License:** with frame generation, this APK is distributed under the **GPL-3.0-or-later** (the `runtime/nvn/vulkan/lsfg/` folder comes from Swap2-Native/Eden). The rest of the code stays MIT. See `NOTICE.md`.

> Like LAS Recomp, this project is made almost entirely with AI (Claude, by Anthropic, through Claude Code), directed, tested and reviewed by a person.
