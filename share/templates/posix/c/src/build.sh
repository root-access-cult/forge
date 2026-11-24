#!/bin/sh
set -e
printf "[*] Compilazione C per @PROJ_NAME@ [@TARGET_ARCH@]...\n"
gcc -Wall -Wextra -O2 src/main.c -o out/@PROJ_NAME@
printf "[+] Compilazione completata: out/@PROJ_NAME@\n"
