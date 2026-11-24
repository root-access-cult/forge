// fib.s - Calcolo Fibonacci in ARM64 (AArch64)
// Assembler:aarch64-linux-gnu-gcc -o fib fib.s
//Esecuzione: ./fib ; echo $?   (mostra il codice di uscita, che è il risultato)

    .text
    .global main


// ------------------------------------------------------------
// Funzione fib: restituisce Fibonacci(n) in x0
// Parametro: x0 = n (intero >= 0)
// Algoritmo iterativo: F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2)
// ------------------------------------------------------------
fib:
    mov r0, x0
