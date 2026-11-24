#!/bin/sh
set -e
printf "[*] Assemblaggio per primo [arm64]...\n"
gcc -nostdlib -no-pie src/main.S -o out/primo
printf "[+] Compilazione completata: out/primo\n"
