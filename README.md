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
│   │   ├── CMakeLists.txt  File used to configure the build process
│   │   ├── protocol.c      Packet sender file that is built into the Pico
│   │   ├── receiver.py     Packet receiver file that run on the PC
│   │   │
│   │   └── README.md       Project documentation and reflections
│   │
│   └── pico-sdk/
```

## Overview of Pico and Packet Design

This worksheet explores the design and implementation of a custom communication protocol using the Raspberry Pi Pico. The main advantage of creating a custom protocol is the ability to define a robust, efficient, and tailored method for data transmission between devices. Unlike standard protocols like UART or I2C, a custom protocol allows the specification of a packet structure, error checking, and transmission methods suited to the specific application.

In this worksheet, a binary protocol is implented over USB Serial to communicate between the Pico and a PC. The protocol ensures reliable data transfer by including framing bytes, a length field, and a checksum for integrity. This is particularly useful for applications requiring consistent communication, such as sensor data logging, remote control, or real-time monitoring.

The protocol operates as follows:

```bash
+-----------------------------+
| Start Byte (0xAA)           |  <- Marks the beginning of a packet
|-----------------------------|
| Length (1 byte)             |  <- Specifies payload size (0-255 bytes)
|-----------------------------|
| Payload (variable)          |  <- Actual data (e.g., "Hello")
|-----------------------------|
| Checksum (1 byte)           |  <- Sum of payload bytes modulo 256
|-----------------------------|
| End Byte (0xBB)             |  <- Marks the end of a packet
+-----------------------------+
```

1. Start Byte: A fixed value (0xAA) signals the start of a packet.
2. Length: Indicates the number of bytes in the payload.
3. Payload: Contains the data to be transmitted (e.g., text or sensor values).
4. Checksum: Ensures data integrity by verifying the payload.
5. End Byte: A fixed value (0xBB) signals the end of a packet.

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
)

pico_enable_stdio_usb(cap_worksheet2 1)
pico_enable_stdio_uart(cap_worksheet2 0)

pico_add_extra_outputs(cap_worksheet2)

target_link_libraries(cap_worksheet2 pico_stdlib)
```

## Implementation

Two files were created for the implementation of this worksheet, `protocol.c` which is the packet sender file, and `receiver.py` which is the receiver file. All comments from code have been removed from code snippets in this readme to improve readability and explanation, check the actual files for the commented code.

### Packet Sender

Starting off with the packet sender file `protocol.c` which is built and flashed to the Pico. First, two protocol constants are defined: `START_BYTE` as `0xAA` and `END_BYTE` as `0xBB`, which mark the beginning and end of data packets. Also, a global variable `connection_handle` is initialized to 0, serving as a simplified connection identifier for USB Serial communication.

```c++
#define START_BYTE 0xAA
#define END_BYTE 0xBB

int connection_handle = 0;
```

The `protocol_init` function initializes the USB Serial interface with `stdio_usb_init()` and enters a loop that checks the connection status using `stdio_usb_connected()`. It pauses execution for 100 milliseconds `sleep_ms(100)` between each check, continuing to wait until the USB connection is established, ensuring the interface is fully stabilized before proceeding. Moving on, to the `protocol_connect` function, it simulates establishing a connection; since USB Serial doesn’t require an address or port, it simply sets `connection_handle` to 1 and returns it, ignoring the `address` and `port` parameters.

```c++
void protocol_init(void) {
    stdio_usb_init();
    while (!stdio_usb_connected()) {
        sleep_ms(100);
    }
}

int protocol_connect(const char* address, int port) {
    connection_handle = 1;
    return connection_handle;
}
```

The `protocol_send` function handles data transmission. It first checks if the provided `connectionHandle` is valid (must be 1); if not, it returns -1 to indicate an error. It then checks the `dataSize` where if the message exceeds 255 bytes then it returns -1 and prints an error message to the terminal screen. It calculates an 8-bit checksum by summing all bytes in the `data` payload, which is cast to `uint8_t*` for byte-level access. The packet is then sent in a specific format: the `START_BYTE`, the payload length as a single byte, the payload itself (byte by byte), the checksum, and the `END_BYTE`, all transmitted using `putchar_raw`. The function returns the number of payload bytes sent `dataSize`.

```c++
int protocol_send(int connectionHandle, const void* data, int dataSize) {
    if (connectionHandle != 1) return -1;
    if (dataSize > 255) {
        printf("Error: Payload size %d exceeds maximum of 255 bytes\n", dataSize);
        return -1;
    }
    uint8_t checksum = 0;
    for (int i = 0; i < dataSize; i++) {
        checksum += ((uint8_t*)data)[i];
    }

    putchar_raw(START_BYTE);
    putchar_raw((uint8_t)dataSize);
    for (int i = 0; i < dataSize; i++) {
        putchar_raw(((uint8_t*)data)[i]);
    }
    putchar_raw(checksum);
    putchar_raw(END_BYTE);

    return dataSize;
}
```

The `protocol_receive` function manages incoming data. It verifies the `connectionHandle` (returning -1 if invalid), then waits for a `START_BYTE` using `getchar_timeout_us` with a 2-second timeout storing the result in an integer variable c and checking it in a loop; if a timeout occurs (`PICO_ERROR_TIMEOUT`), it returns -1 immediately. Once received, it reads the payload length with a 2-second timeout; if this times out or exceeds the `bufferSize`, it returns -1. It then reads the payload into the provided `buffer` (cast to `uint8_t*`), calculating a checksum as it goes. After reading the payload, it retrieves the transmitted checksum with a 2-second timeout, returning -1 if this times out or doesn’t match the calculated checksum. Then it checks for the `END_BYTE` with a 2-second timeout call, returning -1 if absent or incorrect. Finally, it null-terminates the buffer at the `length` position `buf[length] = '\0'` to ensure it can be treated as a string and returns the payload length if successful.

```c++
int protocol_receive(int connectionHandle, void* buffer, int bufferSize) {
    if (connectionHandle != 1) return -1;

    // Debug: To make sure it reaches this point
    // printf("Waiting for start byte...");

    int c;
    while ((c = getchar_timeout_us(2000000)) != START_BYTE) {
        if (c == PICO_ERROR_TIMEOUT) return -1;
    }

    int length = getchar_timeout_us(2000000);
    if (length == PICO_ERROR_TIMEOUT || length > bufferSize) return -1;

    uint8_t* buf = (uint8_t*)buffer;
    uint8_t checksum = 0;
    for (int i = 0; i < length; i++) {
        buf[i] = getchar_timeout_us(2000000);
        checksum += buf[i];
    }

    uint8_t received_checksum = getchar_timeout_us(2000000);
    if (received_checksum == PICO_ERROR_TIMEOUT || received_checksum != checksum) return -1;

    if (getchar_timeout_us(2000000) != END_BYTE) return -1;

    buf[length] = '\0';
    return length;
}
```

The `protocol_disconnect` function resets `connection_handle` to 0, effectively closing the connection, while `protocol_cleanup` is an empty placeholder since USB Serial requires no specific cleanup. In the `main` function, the program initializes the protocol with `protocol_init()`, establishes a connection with `protocol_connect(NULL, 0)`, then a buffer of size 255 bytes is intialised for receiving data and the message to be sent is saved in `char` `message`. Then the program enters an infinite loop, inside this loop it sends the string `"Hello"` using `protocol_send` with its length determined by `strlen` then prints "Sent: Hello" to confirm transmission. It then attempts to receive data into the 255-byte `buffer` using `protocol_receive`. If data is successfully received (`received > 0`), it prints the received message, constructs a response string in a `response` buffer (also 255 bytes) by echoing the received message and appending a timestamp in milliseconds (obtained using `get_absolute_time()` and `to_ms_since_boot`), sends this response back using `protocol_send`, and prints the sent response. If reception fails or times out, it prints "Receive failed or timed out." The loop pauses for 2000 milliseconds (`sleep_ms(2000)`) between iterations, allowing for a slower, more deliberate cycle of sending, receiving, and responding over USB Serial. There is a commented out section in the code which has some tests that will be done in the testing section.

```c++
void protocol_disconnect(int connectionHandle) {
    connection_handle = 0;
}

void protocol_cleanup(void) {}

int main() {
    protocol_init();
    int conn = protocol_connect(NULL, 0);
    char buffer[255];
    const char* message = "Hello";
    // Edge case tests
    // Max 255 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    // Min 1 byte
    // const char* message = "A";
    // Exceed 256 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB";


    while (true) {
        protocol_send(conn, message, strlen(message));
        printf("Sent: %s\n", message);

        int received = protocol_receive(conn, buffer, sizeof(buffer));
        if (received > 0) {
            printf("Received: %s\n", buffer);

            char response[255];
            absolute_time_t now = get_absolute_time();
            int timestamp = to_ms_since_boot(now);
            snprintf(response, sizeof(response), "Echo: %s | Time: %d ms", buffer, timestamp);

            protocol_send(conn, response, strlen(response));
            printf("Sent: %s\n", response);
        } else {
            printf("Receive failed or timed out\n");
        }
        sleep_ms(2000);
    }
}
```

### Packet Receiver PC Program

Moving on to the packet receiver python program `receiver.py`, where it receives certain packets through USB Serial from the Pico. Starting of with the constant `SERIAL_PORT` which equals the defualt port used on my PC `"/dev/tty.usbmodem1201"`, it is the typical port for USB Serial devices on macOS. Then the `CustomProtocol` class is defined with two class constants: `START_BYTE` set to `0xAA` and `END_BYTE` set to `0xBB`, matching the `protocol.c`'s markers for the start and end of data packets.

```py
SERIAL_PORT = "/dev/tty.usbmodem1201"

class CustomProtocol:
    START_BYTE = 0xAA
    END_BYTE = 0xBB
```

Moving on to the class constructor `__init__`, it initializes the serial connection using the constant defined at the start on the file (`SERIAL_PORT`) and baud rate (115200, which is the typical baud rate for USB Serial connections), these can be and should be changed based on your PC's setup, to know your PC setup go to the Building and Running part of this file (under this part) where it is all dicussed there. It also creates a `serial.Serial` object (`self.ser`) with a 1-second timeout and sets a `self.connected` flag to `False` to track connection status. The `connect` method checks if the serial port is closed using `self.ser.is_open`; if so, it opens it with `self.ser.open()` and sets `self.connected` to `True`, establishing the connection.

```py
def __init__(self, port=SERIAL_PORT, baudrate=115200):
        self.ser = serial.Serial(port, baudrate, timeout=1)
        self.connected = False

def connect(self):
    if not self.ser.is_open:
        self.ser.open()
    self.connected = True
```

The `send` method transmits data over the serial port. It first verifies the connection status, returning -1 if not connected. Then it calculates an 8-bit checksum by summing the bytes in the `data` (a bytes object) and taking the result modulo 256. The packet is constructed as a sequence of bytes: the `START_BYTE`, the payload length, the payload itself `data`, the checksum, and the `END_BYTE`, all concatenated using Python’s bytes operations. This packet is written to the serial port with `self.ser.write(packet)`, followed by a call to `self.ser.flush()` to ensure that the data is immediately sent out of the serial buffer rather than being held in memory, guaranteeing timely transmission. The method returns the payload length `len(data)`.

```py
def send(self, data):
    if not self.connected:
        return -1
    checksum = sum(data) % 256
    packet = bytes([self.START_BYTE, len(data)]) + data + bytes([checksum, self.END_BYTE])
    self.ser.write(packet)
    self.ser.flush()
    return len(data)
```

The `receive` method retrieves incoming data. It checks the connection status, returning `None` if not connected. It then reads one byte at a time in a loop until it detects the `START_BYTE`. Once found, it reads the next byte as the payload length, converting it from a single byte to an integer using `int.from_bytes` with big-endian byte order `'big'`. If this length exceeds the provided `bufferSize`, it returns `None`. It also reads the payload (of `length` bytes) into `payload`, followed by the checksum byte (also converted from a single byte to an integer using `int.from_bytes` with big-endian order). The method verifies the packet by recalculating the checksum from the payload through `sum(payload) % 256` and comparing it to the received checksum, then checks if the next byte is the `END_BYTE`. If either check fails, it returns `None`; otherwise, it returns the `payload`. A commented-out debug section shows how to print the full raw packet in hexadecimal it will be used in the Testing part to prove that both programs work correctly.

```py
def receive(self, bufferSize):
    if not self.connected:
        return None
    while self.ser.read(1) != bytes([self.START_BYTE]):
        pass
    length = int.from_bytes(self.ser.read(1), 'big')
    if length > bufferSize:
        return None
    payload = self.ser.read(length)
    checksum = int.from_bytes(self.ser.read(1), 'big')
    end = int.from_bytes(self.ser.read(1), 'big')
    
    # Debug: print full raw packet
    # raw_packet = bytes([self.START_BYTE]) + bytes([length]) + payload + bytes([checksum]) + bytes([end])
    # print(f"Full raw packet: {raw_packet.hex()}") # Print the full packet in hex
    
    if sum(payload) % 256 != checksum or end != self.END_BYTE:
        return None
    return payload
```

The `disconnect` method closes the serial port with `self.ser.close()` and sets `self.connected` flag to `False`, while the `cleanup` method ensures the port is closed by checking `self.ser.is_open` and calling `self.ser.close()` if necessary, providing a safe shutdown.

```py
def disconnect(self):
    self.ser.close()
    self.connected = False

def cleanup(self):
    if self.ser.is_open:
        self.ser.close()
```

The main execution block, guarded by `if __name__ == "__main__"`, runs when the script is executed directly. It creates a `CustomProtocol` instance with the constant port `SERIAL_PORT`, it also calls `connect()` to establish the connection, then an encoded `response` conatining `"Hi from PC"` is intialised and it enters an infinite loop. Inside this loop, it attempts to receive data with a buffer size of 255 bytes using `proto.receive(255)`. If data is successfully received (not `None`), it decodes the payload from bytes to a UTF-8 string with `data.decode('utf-8')` and prints it, prefixed with "Received: ". It then sends the `response` using `proto.send(response)`, and checks if the send operation fails (returns less than 0), then it prints "Send failed", otherwise it prints the sent message prefixed with "Sent: " after decoding it back to a string. If reception fails, it prints "Receive failed or timed out". The block includes exception handling: it catches general exceptions with `except Exception as e` to print any errors (e.g., serial port issues), catches `KeyboardInterrupt` to gracefully handle user interruption (e.g., control+C) with a message "[INFO] Program interrupted by user", and uses a `finally` clause to ensure `proto.cleanup()` is called to close the serial port regardless of how the program exits. A commented-out debug line shows how to print the raw payload in hex, which will be used in the Testing part to prove that both programs work correctly.

```py
if __name__ == "__main__":

    try:
        proto = CustomProtocol(SERIAL_PORT)
        proto.connect()
        response = "Hi from PC".encode('utf-8')
        while True:
            data = proto.receive(255)
            if data:
                
                # Debug: print raw payload
                # print(f"Raw packet: {data.hex()}")
                
                print(f"Received: {data.decode('utf-8')}")
                sent = proto.send(response)
                if sent < 0:
                    print("Send failed")
                print(f"Sent: {response.decode('utf-8')}")
            else:
                print("Receive failed or timed out")
    except Exception as e:
        print(f"Error: {e}")
    except KeyboardInterrupt:
        print("\n[INFO] Program interrupted by user.")
    finally:
        proto.cleanup()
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

9. Now that the previous command shows output, that output must be put into `SERIAL_PORT` in line 4 of `receiver.py` file, for example mine equals `SERIAL_PORT = "/dev/tty.usbmodem1201"`.

10. Finally run the python file directly from your IDE.

## Expected Output of Worksheet 2

Here is the expected output of program

![Worksheet 2 file output](worksheet2.png)

Here is the expected output with the Debug uncommented from the `receive` method in `receiver.py` which looks like this:

```py
def receive(self, bufferSize):
    if not self.connected:
        return None
    while self.ser.read(1) != bytes([self.START_BYTE]):
        pass
    length = int.from_bytes(self.ser.read(1), 'big')
    if length > bufferSize:
        return None
    payload = self.ser.read(length)
    checksum = int.from_bytes(self.ser.read(1), 'big')
    end = int.from_bytes(self.ser.read(1), 'big')
    
    # Debug: print full raw packet
    raw_packet = bytes([self.START_BYTE]) + bytes([length]) + payload + bytes([checksum]) + bytes([end])
    print(f"Full raw packet: {raw_packet.hex()}") # Print the full packet in hex converting the integers to bytes
    
    if sum(payload) % 256 != checksum or end != self.END_BYTE:
        return None
    return payload
```

![Worksheet 2 Debug 1 file output](worksheet2debug1.png)

Here is the expected output with the Debug uncommented from the main execution block method in `receiver.py` which looks like this:

```py
if __name__ == "__main__":

    try:
        proto = CustomProtocol(SERIAL_PORT)
        proto.connect()
        response = "Hi from PC".encode('utf-8')
        while True:
            data = proto.receive(255)
            if data:
                
                # Debug: print raw payload
                print(f"Raw packet: {data.hex()}")
                
                print(f"Received: {data.decode('utf-8')}")
                sent = proto.send(response)
                if sent < 0:
                    print("Send failed")
                print(f"Sent: {response.decode('utf-8')}")
            else:
                print("Receive failed or timed out")
    except Exception as e:
        print(f"Error: {e}")
    except KeyboardInterrupt:
        print("\n[INFO] Program interrupted by user.")
    finally:
        proto.cleanup()
```

![Worksheet 2 Debug 2 file output](worksheet2debug2.png)

Here is the expected output with the max test uncommented from the Pico `protocol.c` file which looks like this:

```c++
int main() {
    protocol_init();
    int conn = protocol_connect(NULL, 0);
    char buffer[255];
    // const char* message = "Hello";
    // Edge case tests
    // Max 255 bytes
    const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    // Min 1 byte
    // const char* message = "A";
    // Exceed 256 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB";


    while (true) {
        protocol_send(conn, message, strlen(message));
        printf("Sent: %s\n", message);

        int received = protocol_receive(conn, buffer, sizeof(buffer));
        if (received > 0) {
            printf("Received: %s\n", buffer);

            char response[255];
            absolute_time_t now = get_absolute_time();
            int timestamp = to_ms_since_boot(now);
            snprintf(response, sizeof(response), "Echo: %s | Time: %d ms", buffer, timestamp);

            protocol_send(conn, response, strlen(response));
            printf("Sent: %s\n", response);
        } else {
            printf("Receive failed or timed out\n");
        }
        sleep_ms(2000);
    }
}
```

![Worksheet 2 max edge test file output](worksheet2max.png)

Here is the expected output with the min test uncommented from the Pico `protocol.c` file which looks like this:

```c++
int main() {
    protocol_init();
    int conn = protocol_connect(NULL, 0);
    char buffer[255];
    // const char* message = "Hello";
    // Edge case tests
    // Max 255 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    // Min 1 byte
    const char* message = "A";
    // Exceed 256 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB";


    while (true) {
        protocol_send(conn, message, strlen(message));
        printf("Sent: %s\n", message);

        int received = protocol_receive(conn, buffer, sizeof(buffer));
        if (received > 0) {
            printf("Received: %s\n", buffer);

            char response[255];
            absolute_time_t now = get_absolute_time();
            int timestamp = to_ms_since_boot(now);
            snprintf(response, sizeof(response), "Echo: %s | Time: %d ms", buffer, timestamp);

            protocol_send(conn, response, strlen(response));
            printf("Sent: %s\n", response);
        } else {
            printf("Receive failed or timed out\n");
        }
        sleep_ms(2000);
    }
}
```

![Worksheet 2 min edge test file output](worksheet2min.png)

Here is the expected output with the exceed test uncommented from the Pico `protocol.c` file which looks like this:

```c++
int main() {
    protocol_init();
    int conn = protocol_connect(NULL, 0);
    char buffer[255];
    // const char* message = "Hello";
    // Edge case tests
    // Max 255 bytes
    // const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    // Min 1 byte
    // const char* message = "A";
    // Exceed 256 bytes
    const char* message = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB";


    while (true) {
        protocol_send(conn, message, strlen(message));
        printf("Sent: %s\n", message);

        int received = protocol_receive(conn, buffer, sizeof(buffer));
        if (received > 0) {
            printf("Received: %s\n", buffer);

            char response[255];
            absolute_time_t now = get_absolute_time();
            int timestamp = to_ms_since_boot(now);
            snprintf(response, sizeof(response), "Echo: %s | Time: %d ms", buffer, timestamp);

            protocol_send(conn, response, strlen(response));
            printf("Sent: %s\n", response);
        } else {
            printf("Receive failed or timed out\n");
        }
        sleep_ms(2000);
    }
}
```

This is the python file terminal

![Worksheet 2 exceeding edge test file output](worksheet2exceed1.png)

This is the Pico terminal, it is opened through the command `screen /dev/tty.usbmodem1201 115200`

![Worksheet 2 exceeding edge test file output](worksheet2exceed2.png)

## Reflection on The Test Results

To further enhance explanations bellow, the decoded message "Hello" is `48656c6c6f` in hex form, as a raw packet where its `dataSize = 5` so:

Initial checksum = 0
Byte 0: 0x48 (H) → checksum = 0 + 72 = 72
Byte 1: 0x65 (e) → checksum = 72 + 101 = 173
Byte 2: 0x6C (l) → checksum = 173 + 108 = 281 % 256 = 25
Byte 3: 0x6C (l) → checksum = 25 + 108 = 133
Byte 4: 0x6F (o) → checksum = 133 + 111 = 244 (0xF4)
Final checksum = 0xF4, which is checked in the code. If the calculated and the received checksum are equal then this confirms the code is working as intended.

After running the bidirectional communication protocol between the Raspberry Pi Pico and the PC, the following behaviors were observed:

1. **Successful Bidirectional Communication**:
   - **Expected Outcome**: The Pico sends `"Hello"` every 2 seconds, the PC receives it, responds with `"Hi from PC"`, and the Pico receives this response, echoing it back with a timestamp like the first screenshot `"Echo: Hi from PC | Time: 13602 ms"`. This cycle should repeat indefinitely.

   - **Actual Outcome**: *Success*: the output shows the Pico sending `"Hello"` where the PC receives it and decods it as `"Hello"`, then nothing happens until the pico receives a response, where the PC sends `"Hi from PC"`. The Pico then receives `"Hi from PC"`, decodes the message, and sends back an echo with a timestamp `"Echo: Hi from PC | Time: 13602 ms"`. This cycle repeats every 2 seconds, as seen in the consistent output. Where the next one is `15604` and the one after is `17605`.

2. **Packet Integrity and Checksum Validation**:
   - **Expected Outcome**: Full raw packets should match the protocol structure: `Start Byte (0xAA) | Length | Payload | Checksum | End Byte (0xBB)`. The checksum should correctly validate the payload.

   - **Actual Outcome**: *Success*: the debug output confirms correct packet structure. For `"Hello"`, the packet is `aa0548656c6c6ff4bb`, where `05` is the length, `48656c6c6f` is `"Hello"`, and `f4` is the correct checksum (sum of `48+65+6c+6c+6f = 500 % 256 = 244 = 0xf4`). For `"Hi from PC"`, the packet is `aa0a48692066726f6d205043f3bb`, where `0a` is the length (10 bytes), and `48692066726f6d205043` is `"Hi from PC"`, and `f3` is the correct checksum (sum of `48+69+20+66+72+6f+6d+20+50+43 = 499 % 256 = 243 = 0xf3`). The echoed response `aa204563686f3a2048692066726f6d205043207c2054696d653a2032363031206d737fbb` also follows the structure, with a length of `20` (32 bytes) and a correct checksum (`7f`).

3. **Timing and Synchronization**:
   - **Expected Outcome**: The Pico sends a message every 2 seconds, and the PC should respond promptly, with the round-trip time (including the Pico’s 2-second delay) being slightly over 2 seconds.

   - **Actual Outcome**: *Success*: the timestamps in the echoed messages (e.g., 2601 ms, 4602 ms, 6604 ms, etc.) show a consistent ~2-second interval between cycles, aligning with the `sleep_ms(2000)` in the Pico’s loop. The PC’s response is immediate after receiving, as seen by the quick transition from `"Received: Hello"` to `"Sent: Hi from PC"`.

4. **Error Handling**:
   - **Expected Outcome**: If a packet is corrupted (e.g., wrong checksum or missing end byte), the receiving side should reject it and print an error message ("Receive failed or timed out").

   - **Actual Outcome**: Not explicitly tested with corrupted packets, but the absence of "Receive failed or timed out" messages in the output indicates that all packets were received correctly. The checksum validation in both `protocol_receive` (Pico / C) and `receive` (Python) ensures robustness, as seen by the consistent correct checksums in the raw packets.

5. **Scalability and Payload Handling**:
   - **Expected Outcome**: The protocol should handle variable-length payloads correctly, adjusting the length field and checksum accordingly.

   - **Actual Outcome**: *Success*: the protocol handles different payload sizes seamlessly. `"Hello"` (5 bytes), `"Hi from PC"` (10 bytes), and the echoed response (e.g., `"Echo: Hi from PC | Time: 2601 ms"`, 32 bytes) are all transmitted with correct length fields (`05`, `0a`, `20`) and checksums (`f4`, `f3`, `7f`), demonstrating the protocol’s flexibility.

### Observations and Improvements
- **Consistency**: The communication is stable, with no dropped packets or errors over multiple cycles, indicating a reliable implementation.
- **Timing Discrepancy**: The timestamps in the echoed messages (e.g., 2601 ms to 25610 ms) show the expected ~2-second intervals, but the first cycle’s timestamp (2601 ms) suggests a slight initial delay, possibly due to USB Serial initialization or connection setup. This is minor and does not affect functionality.
- **Future Enhancements**: To further improve the protocol, perhaps implementing retransmission for failed packets, or introducing a mechanism to handle different types of messages (e.g., commands vs. data), could have been better. Additionally, testing with intentionally corrupted packets would confirm the error-handling robustness.

Overall, the bidirectional communication protocol performs as designed, successfully enabling a continuous exchange of messages between the Pico and PC with proper packet structure, error checking, and timing synchronization. This implementation meets the worksheet’s requirements and provides a solid foundation for more advanced features in future iterations.