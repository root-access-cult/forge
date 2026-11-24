#!/bin/sh
set -e
printf "[*] Compilazione C per primo [x86]...\n"
gcc -Wall -Wextra -O2 src/main.c -o out/primo
printf "[+] Compilazione completata: out/primo\n"
