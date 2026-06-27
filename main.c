#define UART0_BASE 0x20000000
#define UART_TXDATA ((volatile unsigned int *)(UART0_BASE + 0x00))
#define UART_TXCTRL ((volatile unsigned int *)(UART0_BASE + 0x08)) // Added TX Control Register

void uart_putc(char c) {
    // Bit 31 of txdata is the "Full" flag. 
    while ((int)*UART_TXDATA < 0);
    
    // Write character
    *UART_TXDATA = c;
}

void uart_puts(const char *str) {
    while (*str) {
        uart_putc(*str++);
    }
}

__attribute__((section(".text._start"))) void _start(void) {
    // Enable the transmitter by setting Bit 0 (txen) of the TXCTRL register to 1
    *UART_TXCTRL = 0x01;

    uart_puts("Hello World from simulated PolarFire SoC RISC-V Core (E51)!\r\n");

    while (1);
}
