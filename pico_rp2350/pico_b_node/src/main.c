#include <stdint.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "hardware/gpio.h"
#include "hardware/uart.h"
#include "hardware/timer.h"

#define LATTICE_N   32u
#define FB_ROWS     240u
#define UART_BAUD   9600u

/* GP16 = SYNC, GP17..GP20 = bit 4..7 di u[i] (16 livelli di grigio grezzi) */
#define VID_SHIFT   16u
#define VID_MASK    (0x1Fu << VID_SHIFT)
#define DAC_SYNC    0u
#define DAC_BLACK   (1u << VID_SHIFT)

/* Imposta a 1 per vedere invece tutti i 256 bit crudi (0/1) su 64 us! */
define RAW_BIT_DUMP 0

static volatile uint8_t  fb[FB_ROWS][LATTICE_N];
static volatile uint16_t fb_head = 0;

static inline void dac_out(uint32_t v) {
    gpio_put_masked(VID_MASK, v);
}

static inline void dac_gray4(uint8_t nibble) {
    dac_out(DAC_BLACK | ((uint32_t)(nibble & 0x0Fu) << (VID_SHIFT + 1u)));
}

static inline void wait_until_u32(uint32_t target) {
    while ((int32_t)(time_us_32() - target) < 0) {
        tight_loop_contents();
    }
}

/* Core 1: Generatore PAL 50 Hz (312 righe x 64 us = 50.08 Hz, solo codifica!) */
static void core1_pal_video(void) {
    uint32_t t_line = time_us_32();

    while (true) {
        uint16_t head = fb_head; /* snapshot indice riga più recente */

        for (uint16_t line = 0; line < 312u; line++) {
            uint32_t t0 = t_line;
            t_line += 64u;

            if (line < 3u) {
                /* Vertical Sync (impulsi larghi per aggancio stabile CRT) */
                dac_out(DAC_SYNC);  wait_until_u32(t0 + 27u);
                dac_out(DAC_BLACK); wait_until_u32(t0 + 32u);
                dac_out(DAC_SYNC);  wait_until_u32(t0 + 59u);
                dac_out(DAC_BLACK); wait_until_u32(t_line);
                continue;
            }

            /* Horizontal Sync (5 us) + Back Porch nero */
            dac_out(DAC_SYNC);
            wait_until_u32(t0 + 5u);
            dac_out(DAC_BLACK);

            if (line >= 36u && line < (36u + FB_ROWS)) {
                /* Riga visibile: 32 us centrati nella finestra PAL da 52 us */
                uint16_t row = (uint16_t)((head + (line - 36u)) % FB_ROWS);
                wait_until_u32(t0 + 20u);

#if RAW_BIT_DUMP
                /* 256 bit crudi (0=nero, 1=bianco), ~125 ns per bit */
                for (uint32_t i = 0; i < LATTICE_N; i++) {
                    uint8_t byte_val = fb[row][i];
                    for (int b = 7; b >= 0; b--) {
                        dac_gray4((byte_val & (1u << b)) ? 15u : 0u);
                        __asm volatile("nop\nnop\nnop\nnop\nnop\nnop\nnop\nnop");
                    }
                }
                dac_out(DAC_BLACK);
#else
                /* 32 celle grezze, 1 us ciascuna -> 16 livelli puri (u[i] >> 4) */
                uint32_t px_t = t0 + 20u;
                for (uint32_t i = 0; i < LATTICE_N; i++) {
                    dac_gray4(fb[row][i] >> 4);
                    px_t += 1u;
                    wait_until_u32(px_t);
                }
                dac_out(DAC_BLACK);
#endif
            }

            wait_until_u32(t_line);
        }
    }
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

int main(void) {
    /* Inizializza i 5 pin del DAC video (GP16..GP20) */
    gpio_init_mask(VID_MASK);
    gpio_set_dir_masked(VID_MASK, VID_MASK);
    dac_out(DAC_BLACK);

#ifdef PICO_DEFAULT_LED_PIN
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
#endif

    /* UART0 solo RX su GP1 (da 4N35); GP0 tenuto bloccato a massa */
    uart_init(uart0, UART_BAUD);
    uart_set_format(uart0, 8, 1, UART_PARITY_NONE);
    uart_set_translate_crlf(uart0, false);
    gpio_set_function(1, GPIO_FUNC_UART);
    gpio_init(0);
    gpio_set_dir(0, GPIO_IN);
    gpio_pull_down(0);

    /* Avvia la scansione video pura su Core 1 */
    multicore_launch_core1(core1_pal_video);

    /* Core 0: riceve i frame da Nodo A e li versa crudi nel framebuffer */
    uint8_t body[34]; /* [seq, u0..u31, crc8] */
    while (true) {
        if ((uint8_t)uart_getc(uart0) != 0xA5u) continue;

        for (size_t i = 0; i < sizeof(body); i++) {
            body[i] = (uint8_t)uart_getc(uart0);
        }
        if (crc8_07(body, 33u) != body[33]) continue;

        uint16_t next_row = fb_head;
        for (size_t i = 0; i < LATTICE_N; i++) {
            fb[next_row][i] = body[1u + i];
        }
        fb_head = (uint16_t)((next_row + 1u) % FB_ROWS);

#ifdef PICO_DEFAULT_LED_PIN
        gpio_xor_mask(1u << PICO_DEFAULT_LED_PIN);
#endif
    }
}
