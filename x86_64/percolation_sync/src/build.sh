#!/usr/bin/env sh
set -e
mkdir -p /workspace/out
for f in /workspace/src/*.c; do
[ -e "$f" ] || continue
base=$(basename "$f" .c)
gcc -O2 -Wall -Wextra "$f" -o "/workspace/out/$base"
done
for f in /workspace/src/*.s /workspace/src/*.S; do
[ -e "$f" ] || continue
base=$(basename "$f")
base="${base%.*}"
gcc -O2 -Wall -Wextra "$f" -o "/workspace/out/$base"
done
