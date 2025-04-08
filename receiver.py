# Import necessary libraries for serial communication, binary data unpacking, and timing
import serial
import struct
import time

# Define the default serial port for communication with the Pico (specific to macOS)
SERIAL_PORT = "/dev/tty.usbmodem1201" # Adjust this based on your OS and Pico connection

# Define the CustomProtocol class to handle serial communication with the Raspberry Pi Pico
class CustomProtocol:
    # Protocol constants (class-level, immutable)
    START_BYTE = 0xAA # Marks the start of a packet
    END_BYTE = 0xBB # Marks the end of a packet
    
    # Message type identifiers for different data types
    TYPE_STRING = 0x01 # Identifies a string payload
    TYPE_INT    = 0x02 # Identifies a 32-bit integer payload
    TYPE_FLOAT  = 0x03 # Identifies a 32-bit float payload
    TYPE_CUSTOM = 0x04 # Identifies a custom struct payload
    
    # Constructor: Initialize the serial connection
    # Parameters:
    #   port: Serial port name (defaults to SERIAL_PORT)
    #   baudrate: Communication speed in bits per second (defaults to 115200)
    def __init__(self, port=SERIAL_PORT, baudrate=115200):
        # Create a serial object with specified port, baud rate, and 2-second timeout
        self.ser = serial.Serial(port, baudrate, timeout=2)
        self.connected = False # Tracks connection status (False until connect() is called)

    # Method to establish a serial connection
    def connect(self):
        # Check if the serial port is not already open
        if not self.ser.is_open:
            self.ser.open() # Open the serial port
        self.connected = True # Mark the connection as active

    # Method to send data over the serial connection
    # Parameters:
    #   data: Bytes to send as the payload
    #   msg_type: Type identifier for the payload (defaults to TYPE_STRING)
    # Returns: Length of payload sent (excluding type byte) or -1 on failure
    def send(self, data, msg_type=TYPE_STRING):
        if not self.connected: # Check if connection is active
            return -1 # Return error code if not connected
        # Calculate total length: 1 byte for type + payload length
        total_length = 1 + len(data)
        # Compute checksum: sum of type and payload bytes, modulo 256
        checksum = (msg_type + sum(data)) % 256
        # Construct packet: Start + Length + Type + Payload + Checksum + End
        packet = bytes([self.START_BYTE, total_length, msg_type]) + data + bytes([checksum, self.END_BYTE])
        self.ser.write(packet) # Send the packet over the serial port
        self.ser.flush() # Ensure all data is transmitted immediately
        return len(data) # Return the payload length (not including type)

    # Method to receive data from the serial connection
    # Parameters:
    #   bufferSize: Maximum number of payload bytes to accept
    # Returns: Tuple (msg_type, payload) or (None, None) on failure
    def receive(self, bufferSize):
        if not self.connected: # Check if connection is active
            return None, None # Return None if not connected
        
        # Wait for start byte with a 5-second timeout
        start_time = time.time()
        while time.time() - start_time < 5: # Loop until timeout or start byte found
            if self.ser.in_waiting > 0: # Check if data is available in the buffer
                if self.ser.read(1) == bytes([self.START_BYTE]): # Read 1 byte and compare
                    break
            time.sleep(0.01) # Short delay to avoid CPU overload
        else:
            print("Timeout waiting for start byte") # Log timeout error
            return None, None # Return failure

        # Read total length (includes type byte)
        total_length = int.from_bytes(self.ser.read(1), 'big') # Big-endian byte order
        if total_length > bufferSize + 1: # Check if packet exceeds buffer (plus type byte)
            print(f"Error: Total length {total_length} exceeds buffer size {bufferSize}")
            return None, None
        
        # Read message type
        msg_type = int.from_bytes(self.ser.read(1), 'big')
        # Calculate payload length (total length minus type byte)
        payload_length = total_length - 1
        if payload_length < 0: # Validate payload length
            print(f"Error: Invalid payload length {payload_length}")
            return None, None
        
        # Read the payload based on calculated length
        payload = self.ser.read(payload_length)
        if len(payload) != payload_length: # Verify complete read
            print(f"Error: Incomplete payload read. Expected {payload_length}, got {len(payload)}")
            return None, None
        
        # Read checksum and end byte
        checksum = int.from_bytes(self.ser.read(1), 'big')
        end = int.from_bytes(self.ser.read(1), 'big')

        # Verify packet integrity
        calculated_checksum = (msg_type + sum(payload)) % 256 # Calculate expected checksum
        if calculated_checksum != checksum: # Compare with received checksum
            print(f"Checksum mismatch: Expected {checksum}, Calculated {calculated_checksum}")
            return None, None
        if end != self.END_BYTE: # Verify end byte
            print(f"End byte mismatch: Expected {self.END_BYTE}, Got {end}")
            return None, None
        
        # Debug: print full raw packet
        # raw_packet = bytes([self.START_BYTE]) + bytes([total_length]) + bytes([msg_type]) + bytes([payload_length]) + payload + bytes([checksum]) + bytes([end])
        # print(f"Full raw packet: {raw_packet.hex()}") # Print the full packet in hex
        
        return msg_type, payload # Return type and payload on success

    # Method to close the serial connection
    def disconnect(self):
        self.ser.close() # Close the serial port
        self.connected = False # Update connection status

    # Method to ensure resources are cleaned up
    def cleanup(self):
        if self.ser.is_open: # Check if port is still open
            self.ser.close() # Close it if open

# Main execution block: Runs if script is executed directly
if __name__ == "__main__":
    try:
        # Initialize protocol instance with default port
        proto = CustomProtocol(SERIAL_PORT)
        proto.connect() # Establish connection
        response = "Hi from PC".encode('utf-8') # Prepare response message as bytes
        
        # Main loop: Continuously receive and respond
        while True:
            msg_type, data = proto.receive(255) # Receive packet with 255-byte buffer
            if data is not None: # Check if data was received successfully
                # Handle different message types
                if msg_type == proto.TYPE_STRING:
                    try:
                        decoded = data.decode('utf-8') # Attempt to decode as UTF-8 string
                        print(f"Received String: {decoded}")
                    except UnicodeDecodeError: # Handle binary data that isn’t UTF-8
                        print(f"Received Binary String (Length: {len(data)}): {data.hex()[:30]}{'...' if len(data) > 10 else ''}")
                elif msg_type == proto.TYPE_INT:
                    if len(data) == 4: # Check for 32-bit integer size
                        int_val = struct.unpack('<i', data)[0] # Unpack little-endian int
                        print(f"Received Integer: {int_val}")
                    else:
                        print(f"Invalid int payload length: {len(data)} | Raw: {data.hex()}")
                elif msg_type == proto.TYPE_FLOAT:
                    if len(data) == 4: # Check for 32-bit float size
                        float_val = struct.unpack('<f', data)[0] # Unpack little-endian float
                        print(f"Received Float: {float_val}")
                    else:
                        print(f"Invalid float payload length: {len(data)} | Raw: {data.hex()}")
                elif msg_type == proto.TYPE_CUSTOM:
                    if len(data) >= 4: # Check for minimum size (id + name)
                        id_val = struct.unpack('<i', data[:4])[0] # Unpack id
                        name = data[4:].decode('utf-8', errors='ignore').rstrip('\0') # Decode name
                        print(f"Received Custom: {{id: {id_val}, name: {name}}}")
                    else:
                        print(f"Invalid custom payload length: {len(data)} | Raw: {data.hex()}")
                else:
                    print(f"Received Unknown Type (0x{msg_type:02x}): {data.hex()}") # Handle unknown types

                # Send response back to Pico
                sent = proto.send(response, proto.TYPE_STRING) # Send with explicit type
                if sent < 0:
                    print("Send failed") # Log send failure
                else:
                    print(f"Sent: {response.decode('utf-8')}") # Confirm send success
            else:
                print("Receive failed or timed out") # Log receive failure
            time.sleep(0.1) # Short delay to sync with Pico’s 2-second interval

    # Handle exceptions
    except serial.SerialException as e:
        print(f"Serial error: {e}") # Log serial-specific errors
    except Exception as e:
        print(f"Error: {e}") # Log general errors
    except KeyboardInterrupt:
        print("\n[INFO] Program interrupted by user.") # Handle Ctrl+C gracefully
    finally:
        proto.cleanup() # Ensure serial port is closed on exit