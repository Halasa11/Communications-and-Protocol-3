#include <stdint.h>
#include <stdbool.h>

// Protocol constants
#define START_BYTE 0xAA // Byte marking the start of a packet
#define END_BYTE 0xBB // Byte marking the end of a packet
#define MAX_PACKET_SIZE 255 // Maximum total packet size (type + payload)
#define TIMEOUT_US 2000000 // Timeout in microseconds for receiving bytes (2 seconds)

// Message type identifiers
#define TYPE_STRING 0x01 // Identifier for string payloads
#define TYPE_INT    0x02 // Identifier for 32-bit integer payloads
#define TYPE_FLOAT  0x03 // Identifier for 32-bit float payloads
#define TYPE_CUSTOM 0x04 // Identifier for custom struct payloads

// Custom struct
typedef struct {
    int32_t id; // 32-bit integer identifier
    char name[20]; // Tracks connection status
} CustomStruct;

// Connection state structure
typedef struct {
    int handle; // Connection handle (dummy value for this implementation)
    bool connected; // Tracks connection status
} ProtocolConnection;

// API Functions
void protocol_init(void);
int protocol_connect(ProtocolConnection* conn, const char* address, int port);
int protocol_send(ProtocolConnection* conn, uint8_t type, const void* data, int dataSize);
int protocol_receive(ProtocolConnection* conn, uint8_t* type, void* buffer, int bufferSize);
void protocol_disconnect(ProtocolConnection* conn);
void protocol_cleanup(void);