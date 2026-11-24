#include "pico/stdlib.h"

int main(void) {
    setup_default_uart();
    while (true) {
        printf("@PROJ_NAME@ in esecuzione su @TARGET_ARCH@!\n");
        sleep_ms(1000);
    }
}
