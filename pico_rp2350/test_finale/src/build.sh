#!/bin/sh
# Build RP2350 dual-arch (ARM Thumb + RISC-V) -> out/
set -e
SRC="$(cd "$(dirname "$0")" && pwd)"
OUT="$SRC/../out"
mkdir -p "$OUT"
printf '[*] Build RP2350 Dual-Architecture...\n'
arm-none-eabi-as -mcpu=cortex-m33 -mthumb -o "$OUT/main_arm.o" "$SRC/main_arm.S"
arm-none-eabi-objcopy -O binary "$OUT/main_arm.o" "$OUT/main_arm.bin"
riscv64-unknown-elf-as -march=rv32imac -mabi=ilp32 -o "$OUT/main_riscv.o" "$SRC/main_riscv.S"
riscv64-unknown-elf-objcopy -O binary "$OUT/main_riscv.o" "$OUT/main_riscv.bin"
printf '[+] Completato.\n'
