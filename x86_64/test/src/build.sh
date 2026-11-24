#!/bin/sh
set -e
printf "[*] Compilazione C per test [x86]...\n"
gcc -Wall -Wextra -O2 src/main.c -o out/test
printf "[+] Compilazione completata: out/test\n"
