#!/bin/sh
set -e
printf "[*] Assemblaggio per loop_centinaia_io_uart [arm32]...\n"
gcc -nostdlib -no-pie src/main.S -o out/loop_centinaia_io_uart
printf "[+] Compilazione completata: out/loop_centinaia_io_uart\n"
