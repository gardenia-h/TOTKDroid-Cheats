#!/bin/sh
# Host unit tests for runtime/cheatvm.c under ASan / UBSan.
set -eu
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=${OUT:-/tmp/totk_cheatvm_tests}
mkdir -p "$OUT"
gcc -std=gnu11 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -Wall -Wextra \
    -I"$HERE/../runtime" -o "$OUT/test_cheatvm" "$HERE/test_cheatvm.c" -lm
"$OUT/test_cheatvm" "$@"
