#include "pico/stdlib.h"
#include "pico/time.h"
#include "hardware/uart.h"
#include <stdio.h>
#include <string.h>

// Protocol constants
#define START_BYTE 0xAA
#define END_BYTE 0xBB

// Global connection handle (simplified for USB Serial)
int connection_handle = 0;

void protocol_init(void) {
    stdio_usb_init(); // Initialize USB Serial
    while (!stdio_usb_connected()) {
        sleep_ms(100); // Wait for USB connection
    }
}

int protocol_connect(const char* address, int port) {
    // USB Serial doesn't need address/port, just return a handle
    connection_handle = 1;
    return connection_handle;
}

int protocol_send(int connectionHandle, const void* data, int dataSize) {
    // Check if the connection handle is valid; return -1 (error) if not
    if (connectionHandle != 1) return -1;
    // Enforce maximum payload size of 255 bytes
    if (dataSize > 255) {
        printf("Error: Payload size %d exceeds maximum of 255 bytes\n", dataSize);
        return -1;
    }
    // Initialize checksum variable to 0; this will store the 8-bit sum of payload bytes
    uint8_t checksum = 0;
    // Loop through each byte of the data to calculate the checksum
    for (int i = 0; i < dataSize; i++) {
        // Add the current byte to the checksum; cast data to uint8_t* to access bytes
        checksum += ((uint8_t*)data)[i];
    }

    // Send packet: Start + Length + Payload + Checksum + End
    putchar_raw(START_BYTE);
    putchar_raw((uint8_t)dataSize);
    for (int i = 0; i < dataSize; i++) {
        putchar_raw(((uint8_t*)data)[i]);
    }
    putchar_raw(checksum);
    putchar_raw(END_BYTE);

    return dataSize; // Bytes sent (payload only)
}

int protocol_receive(int connectionHandle, void* buffer, int bufferSize) {
    // Check if the connection handle is valid; return -1 (error) if not
    if (connectionHandle != 1) return -1;
    // Debug: To make sure it reaches this point
    // printf("Waiting for start byte...");

    // Wait for start byte
    int c;
    while ((c = getchar_timeout_us(2000000)) != START_BYTE) {
        if (c == PICO_ERROR_TIMEOUT) return -1; // Timeout after 2s
    }

    // Read length
    int length = getchar_timeout_us(2000000);
    if (length == PICO_ERROR_TIMEOUT || length > bufferSize) return -1;

    // Read payload
    uint8_t* buf = (uint8_t*)buffer;
    uint8_t checksum = 0;
    for (int i = 0; i < length; i++) {
        buf[i] = getchar_timeout_us(2000000);
        checksum += buf[i];
    }

    // Read and verify checksum
    uint8_t received_checksum = getchar_timeout_us(2000000);
    if (received_checksum == PICO_ERROR_TIMEOUT || received_checksum != checksum) return -1;

    // Check end byte
    if (getchar_timeout_us(2000000) != END_BYTE) return -1;

    buf[length] = '\0'; // Null-terminate for printing
    return length; // Bytes received
}

void protocol_disconnect(int connectionHandle) {
    connection_handle = 0; // Reset handle
}

void protocol_cleanup(void) {
    // No cleanup needed for USB Serial
}

int main() {
    protocol_init(); // call intialiser
    int conn = protocol_connect(NULL, 0); // establish connection
    char buffer[255]; // Buffer for receiving data
    const char* message = "Hello";
    // Edge case tests
    // Max 255 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    // Min 1 byte
    // const char* message = "A";
    // Exceed 256 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB";

    while (true) {
        protocol_send(conn, message, message); // send packet
        printf("Sent: %s\n", message);

        // Receive response
        int received = protocol_receive(conn, buffer, sizeof(buffer));
        if (received > 0) {
            printf("Received: %s\n", buffer);

            // Get a timestamp
            char response[255];
            absolute_time_t now = get_absolute_time();
            int timestamp = to_ms_since_boot(now);
            snprintf(response, sizeof(response), "Echo: %s | Time: %d ms", buffer, timestamp);

            protocol_send(conn, response, strlen(response));
            printf("Sent: %s\n", response);
        } else {
            printf("Receive failed or timed out\n");
        }
        sleep_ms(2000); // Wait 2 seconds before next cycle
    }
}