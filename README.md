# CAP Worksheet 2

## Prerequisites

- C++17 compatible compiler (e.g., `g++` or `clang++`)
- Pico SDK (included as a submodule)
- Make (for building the project)
- Python 3.x (for the PC-side script)
- PySerial library (`pip install pyserial`)

## Installation

1. Make sure you are in the home directory, if not go to you home directory:

```bash
cd ~
```

2. Create a directory called Pico and navigate to the Pico directory:

```bash
mkdir Pico
```

```bash
cd ~/Pico
```

3. Clone the SDK and navigate into it and update the submodule:

```bash
git clone -b master https://github.com/raspberrypi/pico-sdk.git
```

```bash
cd ~/Pico/pico-sdk
```

```bash
git submodule update --init
```

3. Navigate back to your Pico directory and clone the repository to your Pico directory:

```bash
cd ~/Pico
```

```bash
git clone https://gitlab.uwe.ac.uk/o2-halasa/cap_worksheet2.git
```

## Project Structure

Here is how the file is organized:

```
├── Pico/
│   │
│   ├── cap_worksheet2/
│   │   │
│   │   ├── build/          Folder contains the compiled output, including cap_worksheet2.uf2, which is flashed to the Pico.
│   │   ├── CMakeLists.txt  File used to configure the build process with CMAKE and MAKE
│   │   ├── main.c          Main program with test cases and communication loop
│   │   ├── protocol.c      Implementation of the protocol functions for the Pico which are defined in the header file
│   │   ├── protocol.h      Header file defining protocol constants, structs, and function prototypes
│   │   ├── receiver.py     Python script for receiving and responding to Pico packets on the PC
│   │   │
│   │   └── README.md       Project documentation and reflections
│   │
│   └── pico-sdk/           Pico SDK submodule
```

## Overview of Pico and Packet Design

This worksheet explores the design and implementation of a custom communication protocol using the Raspberry Pi Pico. The main advantage of creating a custom protocol is the ability to define a robust, efficient, and tailored method for data transmission between devices. Unlike standard protocols like UART or I2C, a custom protocol allows the specification of a packet structure, error checking, and transmission methods suited to the specific application.

In this worksheet, a binary protocol is implemented over USB Serial to communicate between the Pico and a PC. The protocol ensures reliable data transfer by including framing bytes, a message type field, a length field, and a checksum for integrity. This is particularly useful for applications requiring consistent communication, such as sensor data logging, remote control, or real-time monitoring.

The protocol optimizes binary format with the following structure:

```bash
+-----------------------------+
| Start Byte (0xAA)           |  <- Marks the beginning of a packet
|-----------------------------|
| Total Length (1 byte)       |  <- Specifies type + payload size (1-255 bytes)
|-----------------------------|
| Type (1 byte)               |  <- Identifies payload type (e.g., 0x01 for string)
|-----------------------------|
| Payload (variable)          |  <- Actual data (e.g., "Hello", 42, 3.14)
|-----------------------------|
| Checksum (1 byte)           |  <- Sum of type + payload bytes modulo 256
|-----------------------------|
| End Byte (0xBB)             |  <- Marks the end of a packet
+-----------------------------+
```

1. Start Byte: A fixed value (0xAA) signals the start of a packet.
2. Total Length: Indicates the number of bytes in the type and payload where 1 byte is for type and the payload is a different size deppending on the message.
3. Type: Indicates the data type (e.g., 0x01 for strings, 0x02 for integers).
4. Payload: Contains the data to be transmitted, interpreted based on type (e.g., text or sensor values).
5. Checksum: Ensures data integrity by verifying the type and payload bytes, modulo 256.
6. End Byte: A fixed value (0xBB) signals the end of a packet.

## Supporting Files

#### CMakeLists file

`CMakeLists.txt` file is used to configure the build process for this project using CMake, which is a cross-platform build system, it is one of the prerequesets to this project. This file defines how the project is compiled and linked.

First line specifies the minimum version required to build the project, therefore if the version installed on a device is newer it could also work. The second line sets a the Pico SDK path and the third line is used for dubuging purposes to make sure the path is correct then the fourth line includes the Pico SDK, which has to be cloned to run the program as it provides essential libraries and tools for developing on Raspberry Pi Pico. Moving on, the project name is defined `cap_worksheet2` with the languages it uses `C`, `CXX` which is C++, `ASM` which is assembly (it is used by SDK). Then the versions are set for the languages for `C` it is C11 and for `CXX` it is C++17. Then the Pico SDK is Initialised. Then the function `add_excutable` defines the excutable file `cap_worksheet2` and then specifies the source files that should be compiled. The next two lines configure the standard I/O for the Raspberry Pi Pico where the first one enables USB-based serial output, and the second one disables UART-based serial output. Moving on, the next line generates additional output formats like the `.uf2` file which is put in the pico when running the program. Finaly, the last line links the Pico Standard Library `pico_stdlib` to the project, providing essential functions such as I/O handling.

```c++
cmake_minimum_required(VERSION 3.13)
set(PICO_SDK_PATH "/Users/omarhalasa/Pico/pico-sdk")
message("current path: ${PICO_SDK_PATH}")
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(cap_worksheet2 C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(cap_worksheet2
    protocol.c
    main.c
)

pico_enable_stdio_usb(cap_worksheet2 1)
pico_enable_stdio_uart(cap_worksheet2 0)

pico_add_extra_outputs(cap_worksheet2)

target_link_libraries(cap_worksheet2 pico_stdlib)
```

## Implementation

Four files were created for the implementation of this worksheet, a header file `protocol.h`, an implementation file `protocol.c` which is the packet sender file, a main testng file 'main.c' which has all the test cases (messages) that are sent from the pico, and the PySerial (Python) file `receiver.py` which is the receiver and echoer file. All comments from code have been removed from code snippets in this readme to improve readability and explanation, check the actual files for full comment documentation of the code.

### Header File

This file defines the protocol’s shared constants and API for the Pico side, it is `protocol.h`. To begin with, it declares constants: `START_BYTE` (0xAA) and `END_BYTE` (0xBB) which mark the beginning and end of packets, `MAX_PACKET_SIZE` (255 bytes) sets the maximum total packet size (including type and payload), `TIMEOUT_US` (2 seconds) defines the timeout for receiving bytes. And message type identifiers which are defined as `TYPE_STRING` (0x01) for string payloads, `TYPE_INT` (0x02) for 32-bit integers, `TYPE_FLOAT` (0x03) for 32-bit floats, and `TYPE_CUSTOM` (0x04) for custom struct payloads, providing a versatile framework for different data types. 

```c++
#define START_BYTE 0xAA
#define END_BYTE 0xBB
#define MAX_PACKET_SIZE 255
#define TIMEOUT_US 2000000

#define TYPE_STRING 0x01
#define TYPE_INT    0x02
#define TYPE_FLOAT  0x03
#define TYPE_CUSTOM 0x04
```

A `CustomStruct` is introduced with an `int32_t id` (32-bit integer identifier) and a `char name[20]` array (for up to 19 characters plus a null terminator), representing a custom data structure that can be transmitted. The `ProtocolConnection` struct tracks connection state with an `int handle` (a dummy connection identifier) and a `bool connected` flag to indicate whether the connection is active.

```c++
typedef struct {
    int32_t id;
    char name[20];
} CustomStruct;

typedef struct {
    int handle;
    bool connected;
} ProtocolConnection;
```

Finally, the file declares six API functions: `protocol_init` to set up the protocol, `protocol_connect` to establish a connection (returning a handle), `protocol_send` to transmit data (with type, payload, and size parameters), `protocol_receive` to retrieve data (storing type and payload in provided buffers), `protocol_disconnect` to terminate the connection, and `protocol_cleanup` to release resources, forming a complete interface for the protocol’s functionality.

```c++
void protocol_init(void);
int protocol_connect(ProtocolConnection* conn, const char* address, int port);
int protocol_send(ProtocolConnection* conn, uint8_t type, const void* data, int dataSize);
int protocol_receive(ProtocolConnection* conn, uint8_t* type, void* buffer, int bufferSize);
void protocol_disconnect(ProtocolConnection* conn);
void protocol_cleanup(void);
```

### Implementation File

Starting off with the packet sender file `protocol.c` which one of the files that is built and flashed to the Pico. First, the `protocol_init` function is intialized and it initializes the USB Serial interface with `stdio_usb_init()` and enters a loop that checks the connection status using `stdio_usb_connected()`. It pauses execution for 100 milliseconds `sleep_ms(100)` between each check, continuing to wait until the USB connection is established, ensuring the interface is fully stabilized before proceeding. Moving on, to the `protocol_connect` function, simulates establishing a connection for USB serial (ignoring `address` and `port` parameters with `(void)` casts to suppress warnings), sets the `conn->handle` to 1, marks `conn->connected` as true, and returns the handle.

```c++
void protocol_init(void) {
    stdio_usb_init();
    while (!stdio_usb_connected()) {
        sleep_ms(100);
    }
}

int protocol_connect(ProtocolConnection* conn, const char* address, int port) {
    (void)address;
    (void)port;
    conn->handle = 1;
    conn->connected = true;
    return conn->handle;
}
```

The `protocol_send` function sends a packet, first validating the connection (`conn->connected` and `conn->handle == 1`), returning -1 if invalid. It then calculates the total packet size (type byte + `dataSize`), checks against `MAX_PACKET_SIZE` which is a constant defined in the header file (255 bytes), it returns -1 and prints an error message to the terminal screen if it exceeds `MAX_PACKET_SIZE`. It also computes an 8-bit checksum by summing the type and payload bytes which is cast to `uint8_t*` for byte level access. The packet is then constructed and sent in a specific format via `putchar_raw`: `START_BYTE`, total size, type, payload bytes, checksum, and `END_BYTE`, returning the payload size `dataSize` on success or -1 on failure.

```c++
int protocol_send(ProtocolConnection* conn, uint8_t type, const void* data, int dataSize) {
    if (!conn->connected || conn->handle != 1) return -1;

    int totalSize = 1 + dataSize;
    if (totalSize > MAX_PACKET_SIZE) {
        printf("Error: Total size %d exceeds maximum of %d bytes\n", totalSize, MAX_PACKET_SIZE);
        return -1;
    }

    uint8_t checksum = type;
    const uint8_t* bytes = (const uint8_t*)data;
    for (int i = 0; i < dataSize; i++) {
        checksum += bytes[i];
    }

    putchar_raw(START_BYTE);
    putchar_raw((uint8_t)totalSize);
    putchar_raw(type);
    for (int i = 0; i < dataSize; i++) {
        putchar_raw(bytes[i]);
    }
    putchar_raw(checksum);
    putchar_raw(END_BYTE);

    return dataSize;
}
```

The protocol_receive function handles incoming packets, verifying the connection through `conn->connected` and `conn->handle == 1`, returning -1 if invalid, and waiting for `START_BYTE` with a 2-second timeout (`getchar_timeout_us(TIMEOUT_US)`) storing the result in an integer variable c and checking it in a loop, returning -1 on timeout (`PICO_ERROR_TIMEOUT`). It also reads the total length with a 2-second timeout; if this times out or exceeds the `bufferSize`, it returns -1. And it reads the type with a 2-second timeout; returning -1 if it times out. It get the payload length by subtracting 1 from the total length since it is the type (1 byte) and the payload. All of these are read into a `uint8_t*` buffer while updating a checksum along the way. Then the received checksum and `END_BYTE` are verified with timeouts, returning -1 if either fails. For strings `TYPE_STRING`, it null-terminates the buffer if space allows, and returns the payload length or -1 on error.

```c++
int protocol_receive(ProtocolConnection* conn, uint8_t* type, void* buffer, int bufferSize) {
    if (!conn->connected || conn->handle != 1) return -1;

    int c;
    while ((c = getchar_timeout_us(TIMEOUT_US)) != START_BYTE) {
        if (c == PICO_ERROR_TIMEOUT) return -1;
    }

    int totalLength = getchar_timeout_us(TIMEOUT_US);
    if (totalLength == PICO_ERROR_TIMEOUT || totalLength > bufferSize + 1) return -1;

    *type = getchar_timeout_us(TIMEOUT_US);
    if (*type == PICO_ERROR_TIMEOUT) return -1;

    int payloadLength = totalLength - 1;
    if (payloadLength < 0) return -1;


    uint8_t* buf = (uint8_t*)buffer;
    uint8_t checksum = *type;
    for (int i = 0; i < payloadLength; i++) {
        int b = getchar_timeout_us(TIMEOUT_US);
        if (b == PICO_ERROR_TIMEOUT) return -1;
        buf[i] = (uint8_t)b;
        checksum += buf[i];
    }

    int received_checksum = getchar_timeout_us(TIMEOUT_US);
    if (received_checksum == PICO_ERROR_TIMEOUT || received_checksum != checksum) return -1;

    int end = getchar_timeout_us(TIMEOUT_US);
    if (end != END_BYTE) return -1;

    if (*type == TYPE_STRING && payloadLength < bufferSize) {
        buf[payloadLength] = '\0';
    }
    return payloadLength;
}
```

The `protocol_disconnect` function resets `conn->connected` to false and `conn->handle` to 0, while `protocol_cleanup` is a no-op placeholder, as USB serial requires no specific cleanup in this implementation. This file provides a robust, error-checked implementation tailored for Pico’s USB serial capabilities.

```c++
void protocol_disconnect(ProtocolConnection* conn) {
    conn->connected = false;
    conn->handle = 0;
}

void protocol_cleanup(void) {}
```

### Packet Receiver and Echoer PC Program

Moving on to the packet receiver and echoer python program `receiver.py`. Starting of with the constant `SERIAL_PORT` which equals the defualt port used on my PC `"/dev/tty.usbmodem1201"`, it is the typical port for USB Serial devices on macOS. Then it defines the `CustomProtocol` class to interface with the Pico over USB serial, and defines class constants matching `protocol.h`: `START_BYTE` (0xAA), `END_BYTE` (0xBB), and type identifiers (`TYPE_STRING=0x01`, `TYPE_INT=0x02`, `TYPE_FLOAT=0x03`, `TYPE_CUSTOM=0x04`).

```py
SERIAL_PORT = "/dev/tty.usbmodem1201"

class CustomProtocol:
    START_BYTE = 0xAA
    END_BYTE = 0xBB

    TYPE_STRING = 0x01
    TYPE_INT    = 0x02
    TYPE_FLOAT  = 0x03
    TYPE_CUSTOM = 0x04
```

The class constructor `__init__` method initializes the serial connection using the constant defined at the start on the file (`SERIAL_PORT`) and baud rate (115200, which is the typical baud rate for USB Serial connections), these can be and should be changed based on your PC's setup, to know your PC setup go to the Building and Running part of this file (under this part) where it is all explained there. It also creates a `serial.Serial` object (`self.ser`) with a 2-second timeout and sets a `self.connected` flag to `False` to track connection status. The `connect` method checks if the serial port is closed using `self.ser.is_open`; if so, it opens it with `self.ser.open()` and sets `self.connected` to `True`, establishing the connection.

```py
def __init__(self, port=SERIAL_PORT, baudrate=115200):
        self.ser = serial.Serial(port, baudrate, timeout=2)
        self.connected = False

def connect(self):
    if not self.ser.is_open:
        self.ser.open()
    self.connected = True
```

The `send` method transmits data over the serial port. It first verifies the connection status, returning -1 if not connected. Then it computes an 8-bit checksum (type + payload sum, modulo 256). The packet is constructed as a sequence of bytes: the `START_BYTE`, total length, type, payload, checksum, and the `END_BYTE`, all concatenated using Python’s bytes operations. This packet is written to the serial port with `self.ser.write(packet)`, followed by a call to `self.ser.flush()` to ensure that the data is immediately sent out of the serial buffer rather than being held in memory, guaranteeing timely transmission. The method returns the payload length `len(data)`.

```py
def send(self, data, msg_type=TYPE_STRING):
    if not self.connected:
        return -1
    total_length = 1 + len(data)
    checksum = (msg_type + sum(data)) % 256
    packet = bytes([self.START_BYTE, total_length, msg_type]) + data + bytes([checksum, self.END_BYTE])
    self.ser.write(packet)
    self.ser.flush()
    return len(data)
```

The `receive` method retrieves incoming packets. It checks the connection status, returning `None` if not connected. waits for `START_BYTE` (5-second timeout). Once found, it reads the next byte as the total length, converting it from a single byte to an integer using `int.from_bytes` with big-endian byte order `'big'`. If this length exceeds the provided `bufferSize`, it returns `None`. It also reads the type into `msg_type` and gets the payload length by subtracting the type 1-byte from the total length, and then reads the payload from `payload_length`, followed by verifying the checksum byte (also converted from a single byte to an integer using `int.from_bytes` with big-endian order). And finally reading the `END_BYTE` The method verifies the packet by recalculating the checksum from the type and payload through `msg_type + sum(payload) % 256` and comparing it to the received checksum. If any check or read fails, it returns `None, None`, logging errors for timeouts or mismatches; otherwise, it returns the `msg_type, payload`. A commented-out debug section shows how to print the full raw packet in hexadecimal it will be used in the Testing part to prove that the packet is sent correctly.

```py
def receive(self, bufferSize):
    if not self.connected:
        return None, None
    
    start_time = time.time()
    while time.time() - start_time < 5:
        if self.ser.in_waiting > 0:
            if self.ser.read(1) == bytes([self.START_BYTE]):
                break
        time.sleep(0.01)
    else:
        print("Timeout waiting for start byte")
        return None, None

    total_length = int.from_bytes(self.ser.read(1), 'big')
    if total_length > bufferSize + 1:
        print(f"Error: Total length {total_length} exceeds buffer size {bufferSize}")
        return None, None
    
    msg_type = int.from_bytes(self.ser.read(1), 'big')
    payload_length = total_length - 1
    if payload_length < 0:
        print(f"Error: Invalid payload length {payload_length}")
        return None, None

    payload = self.ser.read(payload_length)
    if len(payload) != payload_length:
        print(f"Error: Incomplete payload read. Expected {payload_length}, got {len(payload)}")
        return None, None
    
    checksum = int.from_bytes(self.ser.read(1), 'big')
    end = int.from_bytes(self.ser.read(1), 'big')

    calculated_checksum = (msg_type + sum(payload)) % 256
    if calculated_checksum != checksum:
        print(f"Checksum mismatch: Expected {checksum}, Calculated {calculated_checksum}")
        return None, None
    if end != self.END_BYTE:
        print(f"End byte mismatch: Expected {self.END_BYTE}, Got {end}")
        return None, None
    
    # Debug: print full raw packet
    # raw_packet = bytes([self.START_BYTE]) + bytes([total_length]) + bytes([msg_type]) + bytes([payload_length]) + payload + bytes([checksum]) + bytes([end])
    # print(f"Full raw packet: {raw_packet.hex()}") # Print the full packet in hex
    
    return msg_type, payload
```

The `disconnect` method closes the serial port with `self.ser.close()` and sets `self.connected` flag to `False`, updating the connection status, while the `cleanup` method ensures the port is closed by checking `self.ser.is_open` and calling `self.ser.close()` if necessary, providing a safe shutdown.

```py
def disconnect(self):
    self.ser.close()
    self.connected = False

def cleanup(self):
    if self.ser.is_open:
        self.ser.close()
```

The main execution block, guarded by `if __name__ == "__main__"`, runs when the script is executed directly. It creates a `CustomProtocol` instance with the constant port `SERIAL_PORT`, it also calls `connect()` to establish the connection, then an encoded `response` conatining `"Hi from PC"` is intialised and it enters an infinite loop. Inside this loop, it attempts to receive packets with a buffer size of 255 bytes using `proto.receive(255)` and it decods them with based on type: strings (`UTF-8`), integers/floats (little-endian via `struct.unpack`), or custom structs (id + name). It sends the "Hi from PC" `response` for each valid packet, then it prints "Send failed", otherwise it prints the sent message prefixed with "Sent: " after decoding it back to a string. If reception fails, it prints "Receive failed or timed out". The block includes exception handling: it catches general exceptions with `except Exception as e` to print any errors (e.g., serial port issues), catches `KeyboardInterrupt` to gracefully handle user interruption (e.g., Ctrl+C) with a message "[INFO] Program interrupted by user", and uses a `finally` clause to ensure `proto.cleanup()` is called to close the serial port regardless of how the program exits. So it loggs successes and failures, with exception handling for serial errors, general exceptions, and `KeyboardInterrupt`, ensuring cleanup via `finally`.

```py
if __name__ == "__main__":
    try:
        proto = CustomProtocol(SERIAL_PORT)
        proto.connect()
        response = "Hi from PC".encode('utf-8')
        
        while True:
            msg_type, data = proto.receive(255)
            if data is not None:
                if msg_type == proto.TYPE_STRING:
                    try:
                        decoded = data.decode('utf-8')
                        print(f"Received String: {decoded}")
                    except UnicodeDecodeError:
                        print(f"Received Binary String (Length: {len(data)}): {data.hex()[:30]}{'...' if len(data) > 10 else ''}")
                elif msg_type == proto.TYPE_INT:
                    if len(data) == 4:
                        int_val = struct.unpack('<i', data)[0]
                        print(f"Received Integer: {int_val}")
                    else:
                        print(f"Invalid int payload length: {len(data)} | Raw: {data.hex()}")
                elif msg_type == proto.TYPE_FLOAT:
                    if len(data) == 4:
                        float_val = struct.unpack('<f', data)[0]
                        print(f"Received Float: {float_val}")
                    else:
                        print(f"Invalid float payload length: {len(data)} | Raw: {data.hex()}")
                elif msg_type == proto.TYPE_CUSTOM:
                    if len(data) >= 4:
                        id_val = struct.unpack('<i', data[:4])[0]
                        name = data[4:].decode('utf-8', errors='ignore').rstrip('\0')
                        print(f"Received Custom: {{id: {id_val}, name: {name}}}")
                    else:
                        print(f"Invalid custom payload length: {len(data)} | Raw: {data.hex()}")
                else:
                    print(f"Received Unknown Type (0x{msg_type:02x}): {data.hex()}")

                sent = proto.send(response, proto.TYPE_STRING)
                if sent < 0:
                    print("Send failed")
                else:
                    print(f"Sent: {response.decode('utf-8')}")
            else:
                print("Receive failed or timed out")
            time.sleep(0.1)

    except serial.SerialException as e:
        print(f"Serial error: {e}")
    except Exception as e:
        print(f"Error: {e}")
    except KeyboardInterrupt:
        print("\n[INFO] Program interrupted by user.")
    finally:
        proto.cleanup()
```

### Test Cases File

The main.c file serves as a test harness for the protocol, running on the Pico to demonstrate sending and receiving various packet types over USB serial, using `protocol.h`, as it is built and flashed to the Pico. It defines two helper functions: `send_test_packet` to transmit test data and `handle_receive` to process responses.

```c++
#include "protocol.h"

void send_test_packet(ProtocolConnection* conn, int test_case);
void handle_receive(ProtocolConnection* conn);
```

The main function initializes the protocol with `protocol_init()`, establishes a connection via `protocol_connect(&conn, NULL, 0)` (dummy arguments), and enters an infinite loop cycling through seven test cases (0-6, incremented with modulo 7). Each iteration calls `send_test_packet` with the current `test_case`, invokes `handle_receive`, and delays 2 seconds `sleep_ms(2000)` allowing for a slower, more deliberate cycle of sending, receiving, and responding over USB Serial.

```c++
int main() {
    protocol_init();

    ProtocolConnection conn = {0};
    protocol_connect(&conn, NULL, 0);

    static int test_case = 0;
    while (true) {
        send_test_packet(&conn, test_case);
        handle_receive(&conn);
        test_case = (test_case + 1) % 7;
        sleep_ms(2000);
    }

    protocol_disconnect(&conn);
    protocol_cleanup();
    return 0;
}
```

The `send_test_packet` function defines test data: a string ("Hello"), a 32-bit integer (42), a float (3.14f), a `CustomStruct` (`id=123`, `name="Pico"`), a 1-byte payload (0xFF), a 254-byte max payload (pattern 0-253), and a 255-byte overflow payload (exceeding `MAX_PACKET_SIZE`). Based on the `test_case`, it sends one of these using `protocol_send`, printing the sent data (first 10 bytes for large payloads), and logs "Send failed" if `sent < 0`.

```c++
void send_test_packet(ProtocolConnection* conn, int test_case) {
    const char* string_msg = "Hello";
    int32_t int_msg = 42;
    float float_msg = 3.14f;
    CustomStruct custom_msg = {123, "Pico"};
    uint8_t min_payload = 0xFF;
    uint8_t max_payload[254];
    uint8_t overflow_payload[255];

    for (int i = 0; i < 254; i++) {
        max_payload[i] = (uint8_t)(i % 256);
    }
    for (int i = 0; i < 255; i++) {
        overflow_payload[i] = (uint8_t)(i % 256);
    }

    int sent = 0;

    switch (test_case) {
        case 0:
            sent = protocol_send(conn, TYPE_STRING, string_msg, strlen(string_msg));
            printf("Sent String: %s\n", string_msg);
            break;
        case 1:
            sent = protocol_send(conn, TYPE_INT, &int_msg, sizeof(int32_t));
            printf("Sent Integer: %d\n", int_msg);
            break;
        case 2:
            sent = protocol_send(conn, TYPE_FLOAT, &float_msg, sizeof(float));
            printf("Sent Float: %f\n", float_msg);
            break;
        case 3:
            sent = protocol_send(conn, TYPE_CUSTOM, &custom_msg, sizeof(CustomStruct));
            printf("Sent Custom: {id: %d, name: %s}\n", custom_msg.id, custom_msg.name);
            break;
        case 4:
            sent = protocol_send(conn, TYPE_STRING, &min_payload, 1);
            printf("Sent Min Payload (1 byte): 0x%02X\n", min_payload);
            break;
        case 5:
            sent = protocol_send(conn, TYPE_STRING, max_payload, 254);
            printf("Sent Max Payload (254 bytes): [");
            for (int i = 0; i < 10; i++) {
                printf("%02X ", max_payload[i]);
            }
            printf("...]\n");
            break;
        case 6:
            sent = protocol_send(conn, TYPE_STRING, overflow_payload, 255);
            printf("Sent Overflow Payload (255 bytes): [");
            for (int i = 0; i < 10; i++) {
                printf("%02X ", overflow_payload[i]);
            }
            printf("...]\n");
            break;
    }

    if (sent < 0) {
        printf("Send failed\n");
    }
}
```

The `handle_receive` function uses a 255-byte buffer (`MAX_PACKET_SIZE`) and receives packets with `protocol_receive`, printing the type and payload (full string if short, first 10 bytes if long) if successful (`received > 0`). It constructs an echo response with the received type and a timestamp (`get_absolute_time()` and `to_ms_since_boot`), sends it back via `protocol_send`, and logs the result, printing "Receive failed or timed out" if unsuccessful. The unreachable `protocol_disconnect` and `protocol_cleanup` calls follow the loop, completing the program structure. This file thoroughly tests the protocol’s handling of diverse data types and edge cases.

```c++
void handle_receive(ProtocolConnection* conn) {
    char buffer[MAX_PACKET_SIZE];
    uint8_t received_type;

    int received = protocol_receive(conn, &received_type, buffer, sizeof(buffer));
    if (received > 0) {
        if (received_type == TYPE_STRING) {
            printf("Received String (Length: %d): ", received);
            if (received <= 20) {
                buffer[received] = '\0';
                printf("%s\n", buffer);
            } else {
                printf("[");
                for (int i = 0; i < 10; i++) {
                    printf("%02X ", (uint8_t)buffer[i]);
                }
                printf("...]\n");
            }
        } else {
            printf("Received (Type: 0x%02X, Length: %d): ", received_type, received);
            for (int i = 0; i < received && i < 10; i++) {
                printf("%02X ", (uint8_t)buffer[i]);
            }
            if (received > 10) printf("...");
            printf("\n");
        }

        char response[255];
        absolute_time_t now = get_absolute_time();
        int timestamp = to_ms_since_boot(now);
        snprintf(response, sizeof(response), "Echo: Type 0x%02X | Time: %d ms", received_type, timestamp);
        int sent = protocol_send(conn, TYPE_STRING, response, strlen(response));
        if (sent < 0) {
            printf("Echo send failed\n");
        } else {
            printf("Sent: %s\n", response);
        }
    } else {
        printf("Receive failed or timed out\n");
    }
}
```

## Building and running

1. Make sure you are inside the build directory of `cap_worksheet2`, if not go to the build directory:

```bash
cd ~/Pico/cap_worksheet2/build
```

2. Make sure to give the `pico-sdk` path to the compiler here is mine, make sure to change the username:

```bash
export PICO_SDK_PATH=/Users/omarhalasa/Pico/pico-sdk
```

3. Run `cmake` to intialize and generate the necessary build files:

```bash
cmake ..
```

4. Run `make` to compile the source code into an excutable:

```bash
make
```

5. Navigate to the build directory from your file explorer, and look for `.uf2` file, it should be named `cap_worksheet2.uf2`.

6. Press the button on the Pico while plugging it into the computer. This will make it appear as a flash drive to the computer, it could have any name, mine is called `RPI-RP2`.

7. Drag the `.uf2` file and drop it in the connected pico flash drive.

8. Open the terminal cmd app and run the following command to to obtain the name and location of the pico, my output is `/dev/tty.usbmodem1201`:

```bash
ls /dev/tty.usb*
```

9. Now that the previous command shows output, that output must be put into `SERIAL_PORT` in line number 7 of `receiver.py` file, for example mine is `SERIAL_PORT = "/dev/tty.usbmodem1201"`.

10. Finally run the python file directly from your IDE.

## Expected Output of Worksheet 2

Here is the expected output of program from the python terminal view.

![Worksheet 2 file output](worksheet2.png)

Here is the expected output of program from the the Pico terminal, it is opened through the command `screen /dev/tty.usbmodem1201 115200`.

![Worksheet 2 Pico terminal run on its own file output](worksheet2pico.png)

Here is the expected output with the Debug uncommented from the `receive` method in `receiver.py` which looks like this:

```py
def receive(self, bufferSize):
    if not self.connected:
        return None, None
    
    start_time = time.time()
    while time.time() - start_time < 5:
        if self.ser.in_waiting > 0:
            if self.ser.read(1) == bytes([self.START_BYTE]):
                break
        time.sleep(0.01)
    else:
        print("Timeout waiting for start byte")
        return None, None

    total_length = int.from_bytes(self.ser.read(1), 'big')
    if total_length > bufferSize + 1:
        print(f"Error: Total length {total_length} exceeds buffer size {bufferSize}")
        return None, None
    
    msg_type = int.from_bytes(self.ser.read(1), 'big')
    payload_length = total_length - 1
    if payload_length < 0:
        print(f"Error: Invalid payload length {payload_length}")
        return None, None

    payload = self.ser.read(payload_length)
    if len(payload) != payload_length:
        print(f"Error: Incomplete payload read. Expected {payload_length}, got {len(payload)}")
        return None, None
    
    checksum = int.from_bytes(self.ser.read(1), 'big')
    end = int.from_bytes(self.ser.read(1), 'big')

    calculated_checksum = (msg_type + sum(payload)) % 256
    if calculated_checksum != checksum:
        print(f"Checksum mismatch: Expected {checksum}, Calculated {calculated_checksum}")
        return None, None
    if end != self.END_BYTE:
        print(f"End byte mismatch: Expected {self.END_BYTE}, Got {end}")
        return None, None
    
    # Debug: print full raw packet
    raw_packet = bytes([self.START_BYTE]) + bytes([total_length]) + bytes([msg_type]) + bytes([payload_length]) + payload + bytes([checksum]) + bytes([end])
    print(f"Full raw packet: {raw_packet.hex()}") # Print the full packet in hex
    
    return msg_type, payload
```

![Worksheet 2 Raw Packet file output](worksheet2rawpacket.png)

## Reflection on The Test Results

To provide a deeper understanding of the test results, first I will break down the packet structure and checksum calculation for a sample message, such as "Hello" (test case 0).In hexadecimal, "Hello" is 48656c6c6f, with a payload size of 5 bytes. The packet format is `START_BYTE (0xAA) | Total Length (Type + Payload) | Type | Payload | Checksum | END_BYTE (0xBB)`. For "Hello", the type is TYPE_STRING (0x01), so the total length is 1 (type) + 5 (payload) = 6 (0x06). The checksum is calculated as the sum of the type and payload bytes, modulo 256:

Initial checksum = 0
Byte 0: 0x01 (type) → checksum = 0 + 1 = 1
Byte 1: 0x48 (H) → checksum = 1 + 72 = 73
Byte 2: 0x65 (e) → checksum = 73 + 101 = 174
Byte 3: 0x6C (l) → checksum = 174 + 108 = 282 % 256 = 26
Byte 3: 0x6C (l) → checksum = 26 + 108 = 134
Byte 5: 0x6F (o) → checksum = 134 + 111 = 245 (0xF5)
Final checksum = 0xF5, which is checked in the code. If the calculated and the received checksum are equal then this confirms the packet sent and the packet recieved is the same and nothing got corrupted durring the sending or recieving. And that confirms that the full raw packet is `aa06010548656c6c6ff5bb`, which matches the debug output in the Python terminal, confirming the packet structure and checksum integrity.

After running the bidirectional communication protocol between the Raspberry Pi Pico and the PC, the following behaviors were observed:

1. **Successful Bidirectional Communication Across Test Cases:**:
   - **Expected Outcome**: the Pico sends a packet every 2 seconds based on the test case (0-6), cycling through string ("Hello"), integer (42), float (3.14), custom struct (`{id: 123, name: "Pico"}`), minimum payload (1 byte: 0xFF), maximum payload (254 bytes), and overflow payload (255 bytes). The PC should receive each packet, decode it according to its type, and respond with "Hi from PC". The Pico should then receive this response and send an echo message with the received type and a timestamp, such as "Echo: Type 0x01 | Time: 2706 ms". This cycle should repeat indefinitely.

   - **Actual Outcome**: *Success*: the output from both terminals confirms successful communication for test cases 0-5. For test case 0, the Pico sends "Hello", the PC receives and decodes it as "Received String: Hello", and responds with "Hi from PC". The Pico receives this, decodes it, and sends back "Echo: Type 0x01 | Time: 2706 ms", which the PC receives as "Received String: Echo: Type 0x01 | Time: 2706 ms". This pattern repeats for test case 1 (integer: 42), test case 2 (float: 3.14), test case 3 (custom: {id: 123, name: "Pico"}), test case 4 (1-byte: 0xFF), and test case 5 (254 bytes: pattern 0x00 to 0xFD). For test case 6 (255 bytes), the Pico correctly rejects the packet due to exceeding MAX_PACKET_SIZE (255), printing "Send failed" (seen in the Pico terminal), and the PC reports "Receive failed or timed out", as expected. The cycle continues every 2 seconds, as seen in the timestamps (e.g., 2706 ms, 4708 ms, 6709 ms in the Python terminal).

2. **Packet Integrity and Checksum Validation**:
   - **Expected Outcome**: full raw packets should follow the protocol structure: `START_BYTE (0xAA) | Total Length | Type | Payload | Checksum | END_BYTE (0xBB)`. The checksum (type + payload sum, modulo 256) should validate the payload on both the Pico and PC sides.

   - **Actual Outcome**: *Success*: the debug output in the Python terminal confirms correct packet structure for all test cases. For "Hello" (test case 0), the packet is `aa0648656c6cf5bb`, where `06` is the total length, `01` is the type, `48656c6c6f` is the payload, and `f5` is the checksum (as calculated above). For the integer 42 (test case 1), the packet is `aa0502042a000000cb`, where `05` is the length, `02` is the type, `2a000000` is 42 in little-endian 32-bit format, and `cb` is the checksum (`0x02 + 0x2a + 0x00 + 0x00 + 0x00 = 44 % 256 = 203 = 0xcb`). For the float 3.14 (test case 2), the packet is `aa050304c3f54840b3bb`, where `c3f54840` is the IEEE 754 representation of 3.14, and `b3` is the checksum. The custom struct (test case 3) packet is `aa1904187b0000005069636f0000000000000000000000000000abbb`, with `7b000000` as the id (123) and `5069636f` as "Pico", padded with zeros. The 1-byte payload (test case 4) is `aa0201ff00bb`, and the 254-byte payload (test case 5) starts with `aa ff 01 00 01 02 03 04 05 06 07 08 09`, matching the expected pattern. The PC’s response "Hi from PC" is consistently `aa0b0148692066726f6d205043f4bb`, with `0b` as the length, `01` as the type, and `f4` as the checksum (`0x01 + 0x48 + 0x69 + 0x20 + 0x66 + 0x72 + 0x6f + 0x6d + 0x20 + 0x50 + 0x43 = 500 % 256 = 244 = 0xf4`). All checksums match, confirming robust validation on both ends.

3. **Timing and Synchronization**:
   - **Expected Outcome**: the Pico sends a packet every 2 seconds `sleep_ms(2000)`, and the PC should respond promptly, with the round-trip time (including the Pico’s 2-second delay) being slightly over 2 seconds. Timestamps in the echo messages should reflect this interval.

   - **Actual Outcome**: *Success*: the Python terminal shows timestamps like 2706 ms, 4708 ms, 6709 ms, 8711 ms, 10712 ms, 12719 ms, and 14720 ms, with intervals of approximately 2002-2007 ms, aligning with the 2-second delay. The Pico terminal (separate run) shows similar intervals (e.g., 15129 ms, 17131 ms, 19132 ms), confirming the timing consistency. The PC’s response is immediate, as seen by the rapid transition from "Received" to "Sent" in the Python terminal, with the overall cycle time dominated by the Pico’s 2-second delay.

4. **Error Handling and Edge Cases**:
   - **Expected Outcome**: the protocol should handle edge cases correctly: reject packets exceeding MAX_PACKET_SIZE (255 bytes), handle timeouts (2 seconds on Pico, 5 seconds on PC), and validate checksums and end bytes, logging errors like "Receive failed or timed out" or "Checksum mismatch".

   - **Actual Outcome**: *Success*: test case 6 (255-byte payload) is correctly rejected by the Pico, as `protocol_send` checks the total size (1 + 255 = 256 > 255) and returns -1, printing "Send failed". The PC, expecting a packet, times out after 5 seconds and prints "Receive failed or timed out". For test cases 0-5, no "Receive failed or timed out" messages appear, indicating all packets were received correctly. The checksum and end byte validations in `protocol_receive` (Pico) and `receive` (Python) ensure robustness, as seen in the debug output where all checksums match. The PC also correctly handles the 254-byte payload (test case 5), printing the first 10 bytes (`00 01 02 03 04 05 06 07 08 09`) and indicating truncation with "...", as designed.

5. **Data Type Handling and Decoding**:
   - **Expected Outcome**: the PC should correctly decode different data types: strings as UTF-8, integers and floats as 32-bit little-endian, and custom structs as an integer id followed by a null-terminated string. Non-UTF-8 payloads (e.g., 1-byte and 254-byte tests) should be displayed as binary.

   - **Actual Outcome**: *Success*: the PC decodes "Hello" (test case 0) as a string, 42 (test case 1) as an integer, and the custom struct (test case 3) as `{id: 123, name: "Pico"}`. The float (test case 2) is decoded as `3.1400000104904175`, which is a close approximation of 3.14 due to floating-point precision in 32-bit IEEE 754 format (`0x4048f5c3`), as expected. The 1-byte payload (test case 4) is correctly treated as binary (`ff`), and the 254-byte payload (test case 5) is displayed as binary (`00 01 02 03 04 05 06 07 08 09 ...`), matching the pattern sent by the Pico. The echo responses from the Pico are consistently decoded as strings, such as "Echo: Type 0x01 | Time: 2706 ms".

### Observations and Improvements
- **Consistency and Reliability**: the protocol demonstrates stable communication across all test cases (0-5), with no dropped packets or errors, indicating a reliable implementation. The rejection of the 255-byte payload (test case 6) confirms proper boundary checking.
- **Float Precision**: the float value 3.14 is received as `3.1400000104904175`, which is expected due to the inherent imprecision of 32-bit floating-point representation. For applications requiring exact precision, a fixed-point representation or higher precision (e.g., double) could be considered, though this would increase payload size.
- **Timing Discrepancy**: the first timestamp in the Python terminal (2706 ms) suggests a slight initial delay, likely due to USB serial initialization or connection setup. Subsequent intervals (e.g., 4708 - 2706 = 2002 ms) are consistent with the 2-second delay, indicating this is a one-time setup cost and does not affect ongoing communication.
- **Future Enhancements**: to enhance the protocol, implementing a retransmission mechanism for failed packets (e.g., if a checksum fails) could improve reliability in noisy environments. Adding support for more complex data types or a priority-based message system could make the protocol more versatile. Additionally, testing with intentionally corrupted packets (e.g., altering the checksum or end byte) would further validate the error-handling mechanisms. Finally, logging the raw packets on the Pico side (similar to the Python debug output) could aid in debugging both ends simultaneously.

Overall, the bidirectional communication protocol performs as designed, successfully handling a variety of data types, enforcing packet size limits, and maintaining timing synchronization between the Pico and PC. The implementation meets and hopefully exceeds the worksheet's requirements, providing a robust foundation for future enhancements in more complex communication scenarios.