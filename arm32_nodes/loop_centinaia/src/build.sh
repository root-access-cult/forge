#!/bin/sh
set -e
printf "[*] Assemblaggio per loop_centinaia [arm32]...\n"
gcc -nostdlib -no-pie src/main.S -o out/loop_centinaia
printf "[+] Compilazione completata: out/loop_centinaia\n"
