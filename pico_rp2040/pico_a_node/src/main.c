#include <stdint.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/uart.h"
#include "hardware/sync.h"
#include "hardware/structs/rosc.h"

#define KERNEL_FLASH_PTR ((const uint8_t *)0x101FC000u)
#define KERNEL_BYTES     18u
#define KERNEL_HALFWORDS 9u
#define LATTICE_N        32u
#define TICK_MS          50u     /* 20 Hz: comodo per 35 byte @ 9600 baud (36.5 ms) */
#define UART_BAUD        9600u

typedef int32_t (*thumb_kernel_t)(uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3);

__attribute__((aligned(4))) static uint16_t k_sram[KERNEL_HALFWORDS];

extern char __flash_binary_end;

/* Ri-validazione whitelist identica a qasm_to_thumb.py */
static bool validate_kernel(const uint16_t *hw) {
    if (hw[KERNEL_HALFWORDS - 1] != 0x4770u) {
        return false; /* deve terminare con BX LR */
    }
    for (size_t i = 0; i < KERNEL_HALFWORDS - 1; i++) {
        uint16_t w = hw[i];
        uint16_t rd, rn;
        if ((w & 0xFE00u) == 0x1C00u || (w & 0xFE00u) == 0x1E00u) {
            rd = w & 7u; rn = (w >> 3) & 7u;
        } else if ((w & 0xF800u) == 0x0800u) {
            rd = w & 7u; rn = (w >> 3) & 7u;
            if (((w >> 6) & 31u) == 0u) return false; /* vieta LSRS #0 */
        } else if ((w & 0xFFC0u) == 0x4040u) {
            rd = w & 7u; rn = (w >> 3) & 7u;
        } else {
            return false;
        }
        if (rd > 3u || rn > 3u) return false;
    }
    return true;
}

/* Entropia hardware dal Ring Oscillator (spaziata + XOR-fold 4x) */
static uint8_t rosc_bit(void) {
    uint32_t acc = 0;
    for (int k = 0; k < 4; k++) {
        for (int n = 0; n < 16; n++) __asm volatile("nop");
        acc ^= (rosc_hw->randombit & 1u);
    }
    return (uint8_t)(acc & 1u);
}

static uint8_t rosc_byte(void) {
    uint8_t b = 0;
    for (int i = 0; i < 8; i++) {
        b = (uint8_t)((b << 1) | rosc_bit());
    }
    return b;
}

static int8_t rosc_eta(void) {
    /* Mappa 2 bit -> {-1, 0, 0, +1} identica al simulatore Python */
    static const int8_t tbl[4] = {-1, 0, 0, 1};
    uint8_t idx = (uint8_t)((rosc_bit() << 1) | rosc_bit());
    return tbl[idx];
}

static uint8_t crc8_07(const uint8_t *buf, size_t len) {
    uint8_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= buf[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 0x80u) ? (uint8_t)((crc << 1) ^ 0x07u) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

static void blink_error_forever(uint32_t period_ms) {
#ifdef PICO_DEFAULT_LED_PIN
    while (true) {
        gpio_put(PICO_DEFAULT_LED_PIN, 1);
        sleep_ms(period_ms);
        gpio_put(PICO_DEFAULT_LED_PIN, 0);
        sleep_ms(period_ms);
    }
#else
    while (true) { tight_loop_contents(); }
#endif
}

int main(void) {
#ifdef PICO_DEFAULT_LED_PIN
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
#endif

    /* Controllo che il firmware non invada la pagina kernel a 0x101FC000 */
    if ((uintptr_t)&__flash_binary_end >= 0x101FC000u) {
        blink_error_forever(100);
    }

    /* Copia da flash 0x101FC000 e valida prima di eseguire */
    uint16_t tmp[KERNEL_HALFWORDS];
    for (size_t i = 0; i < KERNEL_HALFWORDS; i++) {
        tmp[i] = (uint16_t)KERNEL_FLASH_PTR[2 * i]
               | ((uint16_t)KERNEL_FLASH_PTR[2 * i + 1] << 8);
    }
    if (!validate_kernel(tmp)) {
        /* Lampeggio veloce = nessun kernel valido a 0x101FC000 */
        blink_error_forever(150);
    }
    for (size_t i = 0; i < KERNEL_HALFWORDS; i++) {
        k_sram[i] = tmp[i];
    }
    __asm volatile("dsb\nisb" ::: "memory");

    thumb_kernel_t law_fn = (thumb_kernel_t)((uintptr_t)k_sram | 1u);

    /* UART0 solo TX su GP0; GP1 (RX) bloccato a pull-down */
    uart_init(uart0, UART_BAUD);
    uart_set_format(uart0, 8, 1, UART_PARITY_NONE);
    uart_set_translate_crlf(uart0, false);
    gpio_set_function(0, GPIO_FUNC_UART);
    gpio_init(1);
    gpio_set_dir(1, GPIO_IN);
    gpio_pull_down(1);

    uint8_t u[LATTICE_N];
    uint8_t next_u[LATTICE_N];
    for (size_t i = 0; i < LATTICE_N; i++) {
        u[i] = rosc_byte();
    }

    uint8_t seq = 0;
    uint8_t frame[35];

    while (true) {
        /* 1. Passo di autoevoluzione chiusa con H^0 in SRAM */
        for (size_t i = 0; i < LATTICE_N; i++) {
            uint32_t left   = u[(i + LATTICE_N - 1u) % LATTICE_N];
            uint32_t center = u[i];
            uint32_t right  = u[(i + 1u) % LATTICE_N];
            uint32_t ent    = rosc_byte();

            uint32_t irq = save_and_disable_interrupts();
            int32_t raw = law_fn(left, center, right, ent);
            restore_interrupts(irq);

            int32_t d = (int8_t)(raw & 0xFF);
            if (d > 8)  d = 8;
            if (d < -8) d = -8;

            int32_t v = (int32_t)center + d + (int32_t)rosc_eta();
            if (v < 0) v = 0;
            if (v > 255) v = 255;
            next_u[i] = (uint8_t)v;
        }
        for (size_t i = 0; i < LATTICE_N; i++) {
            u[i] = next_u[i];
        }

        /* 2. Impacchettamento frame one-way: [0xA5][seq][u0..u31][crc8] */
        frame[0] = 0xA5u;
        frame[1] = seq++;
        for (size_t i = 0; i < LATTICE_N; i++) {
            frame[2u + i] = u[i];
        }
        frame[34] = crc8_07(&frame[1], 33u);

        uart_write_blocking(uart0, frame, sizeof(frame));

#ifdef PICO_DEFAULT_LED_PIN
        /* Battito visivo lento (ogni ~0.5 s) */
        if ((seq & 0x07u) == 0u) {
            gpio_xor_mask(1u << PICO_DEFAULT_LED_PIN);
        }
#endif
        sleep_ms(TICK_MS);
    }
}
