#include <stdio.h>
#include "pico/stdlib.h"

int main() {
    // Inizializza lo Standard I/O
    stdio_init_all();
    
    // Riduciamo la frequenza a 9600 baud. 
    // Elimina ogni rischio di overflow o interferenza elettrica sui jumper.
    uart_set_baudrate(uart_default, 9600);
    
    sleep_ms(2000); 

    uint32_t ping_count = 0;
    while (true) {
        // Aggiunto \r (Carriage Return) per i terminali raw
        printf("[PICO 2 -> PICO 1] Heartbeat %d: Bus UART stabilizzato.\r\n", ping_count++);
        sleep_ms(1000);
    }
}
