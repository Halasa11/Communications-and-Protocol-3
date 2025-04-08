#include "protocol.h"
#include "pico/stdlib.h"
#include <stdio.h>
#include <string.h>

// Function prototypes
void send_test_packet(ProtocolConnection* conn, int test_case); // Send test packets
void handle_receive(ProtocolConnection* conn); // Handle received packets

// Main function: Entry point of the program
int main() {
    protocol_init(); // Initialize USB serial communication

    ProtocolConnection conn = {0}; // Initialize connection struct
    protocol_connect(&conn, NULL, 0); // Establish connection (dummy args)

    static int test_case = 0; // Track current test case
    while (true) { // Infinite loop to run tests
        send_test_packet(&conn, test_case); // Send current test packet
        handle_receive(&conn); // Handle any response
        test_case = (test_case + 1) % 7; // Cycle through 7 test cases
        sleep_ms(2000); // Delay 2 seconds between tests
    }

    protocol_disconnect(&conn); // Disconnect (unreachable in this loop)
    protocol_cleanup(); // Clean up (unreachable)
    return 0; // Return success (unreachable)
}

// Send a test packet based on the test case
// Parameters:
//   conn: Pointer to ProtocolConnection struct
//   test_case: Index of the test case (0-6)
void send_test_packet(ProtocolConnection* conn, int test_case) {
    // Define test data
    const char* string_msg = "Hello";           // Test string
    int32_t int_msg = 42;                       // Test integer
    float float_msg = 3.14f;                    // Test float
    CustomStruct custom_msg = {123, "Pico"};    // Test custom struct
    uint8_t min_payload = 0xFF;                 // 1-byte payload for min test
    uint8_t max_payload[254];                   // 254-byte payload for max test
    uint8_t overflow_payload[255];              // 255-byte payload for overflow test

    // Fill max and overflow payloads with a pattern (0 to 253, repeating)
    for (int i = 0; i < 254; i++) {
        max_payload[i] = (uint8_t)(i % 256); // Pattern: 0x00 to 0xFD
    }
    for (int i = 0; i < 255; i++) {
        overflow_payload[i] = (uint8_t)(i % 256); // Pattern: 0x00 to 0xFE
    }

    int sent = 0; // Track bytes sent

    // Select test case
    switch (test_case) {
        case 0: // Test Case 0: Send a string
            sent = protocol_send(conn, TYPE_STRING, string_msg, strlen(string_msg));
            printf("Sent String: %s\n", string_msg);
            break;
        case 1: // Test Case 1: Send an integer
            sent = protocol_send(conn, TYPE_INT, &int_msg, sizeof(int32_t));
            printf("Sent Integer: %d\n", int_msg);
            break;
        case 2: // Test Case 2: Send a float
            sent = protocol_send(conn, TYPE_FLOAT, &float_msg, sizeof(float));
            printf("Sent Float: %f\n", float_msg);
            break;
        case 3: // Test Case 3: Send a custom struct
            sent = protocol_send(conn, TYPE_CUSTOM, &custom_msg, sizeof(CustomStruct));
            printf("Sent Custom: {id: %d, name: %s}\n", custom_msg.id, custom_msg.name);
            break;
        case 4: // Test Case 4: Send minimum payload (1 byte)
            sent = protocol_send(conn, TYPE_STRING, &min_payload, 1);
            printf("Sent Min Payload (1 byte): 0x%02X\n", min_payload);
            break;
        case 5: // Test Case 5: Send maximum payload (254 bytes)
            sent = protocol_send(conn, TYPE_STRING, max_payload, 254);
            printf("Sent Max Payload (254 bytes): [");
            for (int i = 0; i < 10; i++) { // Print first 10 bytes for brevity
                printf("%02X ", max_payload[i]);
            }
            printf("...]\n");
            break;
        case 6: // Test Case 6: Send overflow payload (255 bytes, exceeds limit)
            sent = protocol_send(conn, TYPE_STRING, overflow_payload, 255);
            printf("Sent Overflow Payload (255 bytes): [");
            for (int i = 0; i < 10; i++) { // Print first 10 bytes for brevity
                printf("%02X ", overflow_payload[i]);
            }
            printf("...]\n");
            break;
    }

    if (sent < 0) { // Check if send failed
        printf("Send failed\n");
    }
}

// Handle received packets and send an echo response
// Parameters:
//   conn: Pointer to ProtocolConnection struct
void handle_receive(ProtocolConnection* conn) {
    char buffer[MAX_PACKET_SIZE]; // Buffer for received payload
    uint8_t received_type; // Store received message type

    // Attempt to receive a packet
    int received = protocol_receive(conn, &received_type, buffer, sizeof(buffer));
    if (received > 0) { // Check if data was received
        if (received_type == TYPE_STRING) { // Handle string type
            printf("Received String (Length: %d): ", received);
            if (received <= 20) { // Print short strings fully
                buffer[received] = '\0'; // Null-terminate for safety
                printf("%s\n", buffer);
            } else { // Print first 10 bytes for long payloads
                printf("[");
                for (int i = 0; i < 10; i++) {
                    printf("%02X ", (uint8_t)buffer[i]);
                }
                printf("...]\n");
            }
        } else { // Handle non-string types
            printf("Received (Type: 0x%02X, Length: %d): ", received_type, received);
            for (int i = 0; i < received && i < 10; i++) { // Print up to 10 bytes
                printf("%02X ", (uint8_t)buffer[i]);
            }
            if (received > 10) printf("..."); // Indicate truncation
            printf("\n");
        }

        // Prepare and send echo response
        char response[255]; // Buffer for echo message
        absolute_time_t now = get_absolute_time(); // Get current time
        int timestamp = to_ms_since_boot(now); // Convert to milliseconds
        snprintf(response, sizeof(response), "Echo: Type 0x%02X | Time: %d ms", received_type, timestamp);
        int sent = protocol_send(conn, TYPE_STRING, response, strlen(response)); // Send echo
        if (sent < 0) {
            printf("Echo send failed\n"); // Log failure
        } else {
            printf("Sent: %s\n", response); // Confirm success
        }
    } else {
        printf("Receive failed or timed out\n"); // Log receive failure
    }
}