#include "pico/stdlib.h"
#include <stdio.h>

int main(void) {
    stdio_init_all();
    while (true) {
        printf("RP2040 - @PROJ_NAME@ in esecuzione\n");
        sleep_ms(1000);
    }
}
