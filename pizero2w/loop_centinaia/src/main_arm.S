    .syntax unified
    .global _start

    .text
_start:
    ldr r4, =342
    mov r5, #0          @ contatore dei pacchetti da 100

loop100:
    cmp r4, #100
    blt fine100         @ se resta meno di 100, hai finito
    sub r4, #100                @ BUCO 1: togli 100 da r4
    add r5, #1                  @ BUCO 2: conta un pacchetto in più in r5
    b loop100

fine100:
    b fine100
