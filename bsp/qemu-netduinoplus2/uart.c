#include <stdint.h>
#include "uart.h"

/* USART1 on the STM32F4 family. In QEMU's STM32 machines, USART1 is wired
   to the first serial port, which -nographic connects to your terminal. */
#define USART1_BASE 0x40011000UL
#define USART_SR   (*(volatile uint32_t *)(USART1_BASE + 0x00))
#define USART_DR   (*(volatile uint32_t *)(USART1_BASE + 0x04))
#define USART_CR1  (*(volatile uint32_t *)(USART1_BASE + 0x0C))

#define SR_TXE     (1u << 7)    /* transmit data register empty */
#define CR1_TE     (1u << 3)    /* transmitter enable */
#define CR1_UE     (1u << 13)   /* USART enable */

void uart_init(void)
{
    USART_CR1 = CR1_UE | CR1_TE;
}

void uart_putc(char c)
{
    while (!(USART_SR & SR_TXE)) { }   /* wait until the TX register is free */
    USART_DR = (uint32_t)c;
}

void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n') uart_putc('\r');
        uart_putc(*s++);
    }
}
