//*Scriviamo in C. Guidami passo passo per scrivere una funzione che si serve di Fibonacci come stress test, controllabile tramite UART per ARM32
//*Stampare i risultati su UART
//*Stampare i risultati su file di test
//*Stampare i risultati su file di test
//*Stampare i risultati su file di test
//*Stampare i risultati su file di test
//*Stampare i risultati su file di test
//*Stampare i risultati su file di test
//*Stampare i risultati su file di test
//*Stampare i risultati su file di
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_FIBONACCI 1000
#define MAX_FILE_SIZE 1024

void fibonacci(int n, int *fibonacci) {
    if (n <= 1) {
        *fib
                = n;
                return;


//*Main?
int main() {
    int fibonacci[MAX_FIBONACCI];
    int result;
    int i;
    int fileDescriptor;
        fileDescriptor = open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fileDescriptor == -1) {
            perror("Error opening file");
            return 1;
        

            //*Mi spieghi il codice che abbiamo scritto?
            fibonacci(0, fibonacci);
            fibonacci(1, fibonacci);
            fibonacci(2, fibonacci);
            fibonacci
