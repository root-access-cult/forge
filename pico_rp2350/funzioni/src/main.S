.global _start
.syntax unified
.cpu cortex-m33
.data
array: .word 15, 3, 22, 8, 1, 14, 7, 19
.space 32
.text
_start:
    mov r0, =array
    mov r1, #0
    mov r2, #8
    mov r3, #0
    mov r4, #0
    mov r5, #0
    mov r6, #0
loop:
    ldr r1, [r0]
    b calcola_somma
    b trova_massimo
    b trova_minimo
    b conta_pari
    b calcola_media
    add r0, r0, #4
    subs r2, #1

    b _end
_end: b _emd


calcola_somma:

trova_massimo:
trova_minimo:
conta_pari:
calcola_media:

