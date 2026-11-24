#!/bin/sh
set -e
printf "[*] Compilazione C per verifica64 [x86_64]...\n"
gcc -Wall -Wextra -O2 src/main.c -o out/verifica64
printf "[+] Compilazione completata: out/verifica64\n"
