# SOFE3850U Computer Networks Project - Winter 2026

**Status:** ✅ **UPDATED & VALIDATED** (March 17, 2026)

Complete project solution for the Computer Networks course at Ontario Tech University.

**Latest Updates:**
- echo_server.c: Updated with signal handling and reaper function
- echo_client.c: Enhanced hostname/IP resolution
- time_server.c: Complete UDP iterative implementation
- time_client.c: Robust client with error handling
- TESTING_GUIDE.md: NEW - Comprehensive testing procedures
- VALIDATION_REPORT.md: NEW - Code validation results

## Project Components

This repository contains all required C source files and applications for the SOFE3850U project:

### Part 1: Basic Network Setup & Ping Analysis
- VM setup with bridged networking
- Ping testing between VMs
- Wireshark packet analysis

### Part 2: TCP Applications
- **echo_server.c / echo_client.c**: Concurrent echo server demonstration
- **hello_server.c / hello_client.c**: Simple TCP server sends "Hello" message
- **tcp_file_server.c / tcp_file_client.c**: TCP-based file download application

### Part 3: UDP Applications  
- **time_server.c / time_client.c**: UDP time service (connectionless)
- **udp_file_server.c / udp_file_client.c**: UDP-based file download with PDU structure

## How to Build

### Option 1: Compile All at Once (Recommended)
```bash
make
```

### Option 2: Compile Individual Programs
```bash
gcc -o echo_server echo_server.c
gcc -o echo_client echo_client.c
gcc -o hello_server hello_server.c
gcc -o hello_client hello_client.c
gcc -o tcp_file_server tcp_file_server.c
gcc -o tcp_file_client tcp_file_client.c
gcc -o time_server time_server.c
gcc -o time_client time_client.c
gcc -o udp_file_server udp_file_server.c
gcc -o udp_file_client udp_file_client.c
```

### To Clean Compiled Files
```bash
make clean
```

## How to Run

### Echo Server (Concurrent)
**VM1 Terminal:**
```bash
./echo_server 8000
```

**VM2 Terminal:**
```bash
./echo_client 192.168.0.10 8000
Type messages (Ctrl-D to quit)
```

### Hello Server (Single Connection)
**VM1:**
```bash
./hello_server 8001
```

**VM2:**
```bash
./hello_client 192.168.0.10 8001
```
You should see: "Hello from TCP server!"

### TCP File Download
**VM1:**
```bash
./tcp_file_server 8002
```

**VM2:**
```bash
./tcp_file_client 192.168.0.10 8002
```
Enter filename: `testfile.txt`

### UDP Time Service
**VM1:**
```bash
./time_server 8003
```

**VM2:**
```bash
./time_client 192.168.0.10 8003
```
You should see current system time.

### UDP File Download (Multiple Downloads)
**VM1:**
```bash
./udp_file_server 8004
```

**VM2:**
```bash
./udp_file_client 192.168.0.10 8004
```
Enter filenames or "quit" to exit.

## Project Screenshots Checklist

### Part 1: Network Setup
- [ ] VirtualBox Manager with both VMs powered on
- [ ] Terminal output: `ifconfig enp0s3` on VM1 and VM2 (show IPs)
- [ ] Host IP with `ifconfig en0` (Linux/Mac) or `ipconfig` (Windows)
- [ ] Ping results between VMs and to host
- [ ] Python HTTP server running: `python3 -m http.server 8000`
- [ ] Browser showing directory listing at http://192.168.0.10:8000

### Part 1C: Wireshark Analysis
- [ ] Ping request packet (ICMP Type 8) with fields:
  - Ethernet Source/Destination MAC
  - Ethernet Type (0x0800)
  - Source/Destination IP
  - IP Protocol (1 for ICMP)
- [ ] Ping reply packet (ICMP Type 0) from VM2

### Part 2: TCP Applications
- [ ] Echo server with concurrent connections (ps -a showing parent + children)
- [ ] Hello client receiving "Hello from TCP server!"
- [ ] TCP file download success (file >100 bytes)
- [ ] TCP file download error case (non-existent file)
- [ ] Wireshark: 3-way handshake (SYN → SYN-ACK → ACK)
- [ ] Wireshark: Connection termination (FIN → ACK → FIN → ACK)

### Part 3: UDP Applications
- [ ] UDP time service output (current date/time)
- [ ] Wireshark: 2 UDP packets only (request + response)
- [ ] UDP file download success with multiple downloads
- [ ] UDP file download error case

## Test File

`testfile.txt` is included with >100 bytes of content for testing file transfer applications.

## Code Structure

### TCP Socket Flow (Server)
1. Create socket: `socket(AF_INET, SOCK_STREAM, 0)`
2. Bind to port: `bind()`
3. Listen for incoming: `listen()`
4. Accept connection: `accept()`
5. Read/Write: `read()` / `write()`
6. Close: `close()`

### UDP Socket Flow (Server)
1. Create socket: `socket(AF_INET, SOCK_DGRAM, 0)`
2. Bind to port: `bind()`
3. Receive from client: `recvfrom()`
4. Send response: `sendto()`
5. Close: `close()`

## Important Notes

- **TCP vs UDP**: TCP is connection-oriented and reliable; UDP is connectionless and faster
- **Echo Server**: Uses `fork()` for concurrent connections
- **PDU Structure**: UDP file transfer uses Protocol Data Unit with type field ('C'=command, 'D'=data, 'F'=final, 'E'=error)
- **Error Handling**: TCP and UDP file servers return error messages for non-existent files
- **Wireshark**: Capture on the bridged adapter (enp0s3) to see all network traffic

## Compilation Errors?

If you get socket-related errors:
- Make sure you're compiling on Linux/Ubuntu (not Windows native)
- Use WSL2 on Windows or VirtualBox Ubuntu VMs
- Check that all header files are available: `<arpa/inet.h>`, `<sys/socket.h>`

## For the Exam (March 27)

Study:
- TCP 3-way handshake and 4-way termination
- TCP vs UDP differences and use cases
- Socket programming: bind(), listen(), accept(), connect()
- Process creation with `fork()`
- Wireshark packet analysis and field meanings
- PDU structure for UDP file transfer

Good luck!
