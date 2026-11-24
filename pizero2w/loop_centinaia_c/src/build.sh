#!/bin/sh
set -e
printf "[*] Compilazione C per loop_centinaia_c [arm64]...\n"
gcc -Wall -Wextra -O2 src/main.c -o out/loop_centinaia_c
printf "[+] Compilazione completata: out/loop_centinaia_c\n"
