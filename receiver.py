import serial # Handles serial communication

# Constant
SERIAL_PORT = "/dev/tty.usbmodem1201"

# Define the CustomProtocol class to manage communication with the Raspberry Pi Pico
class CustomProtocol:
    START_BYTE = 0xAA # Class constant: Start byte to mark the beginning of a packet
    END_BYTE = 0xBB # Class constant: End byte to mark the end of a packet
    
    # Constructor: Initialize the serial connection with a port and baud rate
    def __init__(self, port=SERIAL_PORT, baudrate=115200):
        # Create a serial object with the specified port, baud rate, and 1-second timeout
        self.ser = serial.Serial(port, baudrate, timeout=2)
        self.connected = False # Track connection status; initially not connected

    # Method to establish a connection over the serial port
    def connect(self):
        # Check if the serial port is not already open
        if not self.ser.is_open:
            self.ser.open() # Open the serial port if it’s closed
        self.connected = True # Mark the connection as active

    # Method to send data over the serial connection
    def send(self, data):
        # Check if connected; return -1 (error) if not
        if not self.connected:
            return -1
        # Calculate the checksum as the sum of data bytes modulo 256
        checksum = sum(data) % 256
        # Construct the packet: Start byte + Length + Payload + Checksum + End byte
        packet = bytes([self.START_BYTE, len(data)]) + data + bytes([checksum, self.END_BYTE])
        self.ser.write(packet) # Write the packet to the serial port
        self.ser.flush() # Ensure data is sent immediately
        return len(data) # Return the number of payload bytes sent

    # Method to receive data from the serial connection
    def receive(self, bufferSize):
        # Check if connected; return None (error) if not
        if not self.connected:
            return None
        # Debug: To make sure it reaches this point
        # print("Waiting for start byte...")
        # Wait for the start byte by reading 1 byte at a time until it matches START_BYTE
        while self.ser.read(1) != bytes([self.START_BYTE]):
            pass # Loop until the start byte is found
        # Read the length byte and convert it from bytes to an integer
        length = int.from_bytes(self.ser.read(1), 'big')
        # Check if the payload length exceeds the buffer size; return None if too large
        if length > bufferSize:
            return None
        # Read the payload based on the specified length
        payload = self.ser.read(length)
        if len(payload) != length: # Incomplete read
            return None
        # Read the checksum byte and convert it to an integer
        checksum = int.from_bytes(self.ser.read(1), 'big')
        # Read the end byte and convert it to an integer
        end = int.from_bytes(self.ser.read(1), 'big')
        
        # Debug: print full raw packet
        # raw_packet = bytes([self.START_BYTE]) + bytes([length]) + payload + bytes([checksum]) + bytes([end])
        # print(f"Full raw packet: {raw_packet.hex()}") # Print the full packet in hex converting the integers to bytes
        
        # Verify the checksum and end byte; return None if either fails
        if sum(payload) % 256 != checksum or end != self.END_BYTE:
            return None
        return payload # Return the payload if the packet is valid

    # Method to close the serial connection
    def disconnect(self):
        self.ser.close() # Close the serial port
        self.connected = False # Update connection status to disconnected

    # Method to clean up resources by ensuring the serial port is closed
    def cleanup(self):
        # Check if the serial port is open
        if self.ser.is_open:
            self.ser.close() # Close it if it’s open

# Main execution block: Runs if the script is executed directly
if __name__ == "__main__":
    
    try:
        # Create an instance of CustomProtocol with the specified port (adjust as needed)
        proto = CustomProtocol(SERIAL_PORT)
        proto.connect() # Establish the connection
        response = "Hi from PC".encode('utf-8')  # Encode response as bytes
        # Enter an infinite loop to continuously receive data
        while True:
            # Attempt to receive a packet with a max buffer size of 255 bytes
            data = proto.receive(255)
            # Check if data was received successfully (not None)
            if data:
                
                # Debug: print raw payload
                # print(f"Raw packet: {data.hex()}")
                
                # Decode the payload from bytes to a UTF-8 string and print it
                print(f"Received: {data.decode('utf-8')}")
                # Send response back to Pico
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