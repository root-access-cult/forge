#!/bin/sh
set -e
printf "[*] Assemblaggio per @PROJ_NAME@ [@TARGET_ARCH@]...\n"
gcc -nostdlib -no-pie src/main.S -o out/@PROJ_NAME@
printf "[+] Compilazione completata: out/@PROJ_NAME@\n"
