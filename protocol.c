#include "pico/stdlib.h"
#include "hardware/uart.h"

#define UART_ID uart0
#define BAUD_RATE 115200

void send_packet(uint8_t packet_type, uint8_t *data, uint8_t length) {
    uint8_t checksum = packet_type ^ length;
    
    uart_putc(UART_ID, 0x7E);  // Start Byte
    uart_putc(UART_ID, packet_type);
    uart_putc(UART_ID, length);
    
    for (uint8_t i = 0; i < length; i++) {
        uart_putc(UART_ID, data[i]);
        checksum ^= data[i];
    }

    uart_putc(UART_ID, checksum);  // Send Checksum
}

int main() {
    stdio_init_all();
    uart_init(UART_ID, BAUD_RATE);
    
    while (1) {
        uint8_t message[] = "Hello";
        send_packet(0x01, message, 5);
        sleep_ms(1000);
    }
}
