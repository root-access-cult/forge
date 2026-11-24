.global _start
_start:

ldr r1, =0xFF201000
ldr r4, =342
mov r5, #0
mov r6, #0
mov r7, #0

loop100:    cmp r4, #100
blt loop10
sub r4, r4, #100
add r5, r5, #1
b loop100

loop10:     cmp r4, #10
blt loop1
sub r4, r4, #10
add r6, r6, #1
b loop10

loop1:
cmp r4, #0      
beq ascii       
sub r4, r4, #1
add r7, r7, #1
b loop1

ascii:	
add r5, #48
add r6, #48
add r7, #48
b print


print:
strb r5, [r1]
strb r6, [r1]
strb r7, [r1]



