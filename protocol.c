#include "protocol.h"
#include "pico/stdlib.h"
#include "pico/time.h"
#include <stdio.h>
#include <string.h> 

// Initialize the protocol by setting up USB serial communication
void protocol_init(void) {
    stdio_usb_init(); // Initialize USB serial interface
    // Wait until USB connection is established
    while (!stdio_usb_connected()) {
        sleep_ms(100); // Delay 100ms between checks
    }
}

// Establish a connection (dummy implementation for USB serial)
// Parameters:
//   conn: Pointer to ProtocolConnection struct
//   address: Unused (placeholder for future network support)
//   port: Unused (placeholder for future network support)
// Returns: Connection handle (always 1)
int protocol_connect(ProtocolConnection* conn, const char* address, int port) {
    (void)address; // Suppress unused parameter warning
    (void)port; // Suppress unused parameter warning
    conn->handle = 1; // Set dummy handle value
    conn->connected = true; // Mark connection as active
    return conn->handle; // Return handle
}

// Send a packet over the serial connection
// Parameters:
//   conn: Pointer to ProtocolConnection struct
//   type: Message type identifier (e.g., TYPE_STRING)
//   data: Pointer to payload data
//   dataSize: Size of payload in bytes
// Returns: Number of payload bytes sent or -1 on failure
int protocol_send(ProtocolConnection* conn, uint8_t type, const void* data, int dataSize) {
    if (!conn->connected || conn->handle != 1) return -1; // Check connection validity

    int totalSize = 1 + dataSize; // Total size includes type byte
    // Check if packet exceeds maximum size
    if (totalSize > MAX_PACKET_SIZE) {
        printf("Error: Total size %d exceeds maximum of %d bytes\n", totalSize, MAX_PACKET_SIZE);
        return -1; // Return error code
    }

    // Calculate checksum: type + sum of payload bytes
    uint8_t checksum = type;
    const uint8_t* bytes = (const uint8_t*)data; // Cast data to byte array
    for (int i = 0; i < dataSize; i++) {
        checksum += bytes[i]; // Add each byte to checksum (modulo 256 implicit)
    }

    // Construct and send the packet
    putchar_raw(START_BYTE); // Send start byte
    putchar_raw((uint8_t)totalSize); // Send total length (type + payload)
    putchar_raw(type); // Send message type
    for (int i = 0; i < dataSize; i++) {
        putchar_raw(bytes[i]); // Send each payload byte
    }
    putchar_raw(checksum); // Send checksum
    putchar_raw(END_BYTE); // Send end byte

    return dataSize; // Return number of payload bytes sent
}

// Receive a packet from the serial connection
// Parameters:
//   conn: Pointer to ProtocolConnection struct
//   type: Pointer to store received message type
//   buffer: Buffer to store payload
//   bufferSize: Maximum size of buffer
// Returns: Number of payload bytes received or -1 on failure
int protocol_receive(ProtocolConnection* conn, uint8_t* type, void* buffer, int bufferSize) {
    if (!conn->connected || conn->handle != 1) return -1; // Check connection validity

    int c;
    // Wait for start byte with timeout
    while ((c = getchar_timeout_us(TIMEOUT_US)) != START_BYTE) {
        if (c == PICO_ERROR_TIMEOUT) return -1; // Return error on timeout
    }

    // Read total length (type + payload)
    int totalLength = getchar_timeout_us(TIMEOUT_US);
    if (totalLength == PICO_ERROR_TIMEOUT || totalLength > bufferSize + 1) return -1; // Validate length

    // Read message type
    *type = getchar_timeout_us(TIMEOUT_US);
    if (*type == PICO_ERROR_TIMEOUT) return -1; // Check for timeout

    // Calculate payload length (total minus type byte)
    int payloadLength = totalLength - 1;
    if (payloadLength < 0) return -1; // Validate payload length

    // Read payload into buffer
    uint8_t* buf = (uint8_t*)buffer; // Cast buffer to byte array
    uint8_t checksum = *type; // Initialize checksum with type
    for (int i = 0; i < payloadLength; i++) {
        int b = getchar_timeout_us(TIMEOUT_US); // Read each byte
        if (b == PICO_ERROR_TIMEOUT) return -1; // Check for timeout
        buf[i] = (uint8_t)b; // Store byte in buffer
        checksum += buf[i]; // Update checksum
    }

    // Read and verify checksum
    int received_checksum = getchar_timeout_us(TIMEOUT_US);
    if (received_checksum == PICO_ERROR_TIMEOUT || received_checksum != checksum) return -1;

    // Read and verify end byte
    int end = getchar_timeout_us(TIMEOUT_US);
    if (end != END_BYTE) return -1;

    // Null-terminate strings if space allows
    if (*type == TYPE_STRING && payloadLength < bufferSize) {
        buf[payloadLength] = '\0'; // Add null terminator for safety
    }
    return payloadLength; // Return number of payload bytes received
}

// Disconnect from the serial connection
// Parameters:
//   conn: Pointer to ProtocolConnection struct
void protocol_disconnect(ProtocolConnection* conn) {
    conn->connected = false; // Mark connection as inactive
    conn->handle = 0; // Reset handle
}

// Clean up protocol resources (currently a no-op)
void protocol_cleanup(void) {
    // Nothing to clean up in this implementation
}