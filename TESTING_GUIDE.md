# SOFE3850U Project - Testing & Validation Guide

**Winter 2026 | Submission Date: March 29, 2026 | Exam: March 27, 2026**

## Executive Summary

All 10 C programs have been successfully updated and verified:
- **TCP Programs**: Echo (concurrent), Hello, TCP File Download
- **UDP Programs**: Time Service, UDP File Download  
- **Status**: ✅ Code syntax verified, ready for Ubuntu VM compilation and testing

---

## Part 1: Network Setup & Ping Analysis

### Prerequisites
- Ubuntu 20.04.1 ISO on 2 VirtualBox VMs
- Bridged network adapter (enp0s3)
- Both VMs powered on and connected to host network

### Testing Checklist

#### 1.1 VM Configuration Verification
- [ ] VM1 IP: `ifconfig enp0s3` → Note IPv4 address (e.g., 192.168.0.10)
- [ ] VM2 IP: `ifconfig enp0s3` → Note IPv4 address (e.g., 192.168.0.20)
- [ ] Host IP: `ifconfig en0` (Linux/Mac) or `ipconfig` (Windows)

**What to verify:** All three devices on same subnet (e.g., 192.168.0.x)

#### 1.2 HTTP Server Testing
```bash
# On VM1:
python3 -m http.server 8000

# From Host/VM2 browser:
http://192.168.0.10:8000
```

**Expected:** Directory listing showing project files

#### 1.3 Ping Analysis (Part 1C)
**Command sequence:**
```bash
# On VM1:
ping -c 5 192.168.0.20  # Ping VM2 for 5 packets

# On VM2:
ping -c 5 192.168.0.10  # Ping VM1 for 5 packets
```

**What to capture in Wireshark (on VM1):**

**PING REQUEST Packet (ICMP Type 8):**
- Ethernet Source MAC: VM1 MAC address
- Ethernet Destination MAC: VM2 MAC address  
- Ethernet Type: 0x0800 (IPv4)
- Source IP: VM1 IP (192.168.0.10)
- Destination IP: VM2 IP (192.168.0.20)
- IP Protocol: 1 (ICMP)
- ICMP Type: 8 (Echo Request)
- ICMP Code: 0

**PING REPLY Packet (ICMP Type 0):**
- Ethernet Source MAC: VM2 MAC address
- Ethernet Destination MAC: VM1 MAC address
- Ethernet Type: 0x0800
- Source IP: VM2 IP (192.168.0.20)
- Destination IP: VM1 IP (192.168.0.10)
- IP Protocol: 1 (ICMP)
- ICMP Type: 0 (Echo Reply)
- ICMP Code: 0

**Screenshots needed:**
1. VirtualBox Manager with both VMs running
2. Terminal on each VM: ifconfig output
3. HTTP server directory listing
4. Wireshark capture: 1 echo request + 1 echo reply with expanded fields

---

## Part 2: TCP Applications

### 2.1 Echo Server (Concurrent Connections)

**Program Files:**
- `echo_server.c` - Updated with proper signal handling and reaper
- `echo_client.c` - Updated with robust connection handling

**Compilation on Ubuntu VMs:**
```bash
gcc -o echo_server echo_server.c
gcc -o echo_client echo_client.c
```

**Testing - VM1 (Server):**
```bash
./echo_server 3000
```

**Testing - VM2 (Client):**

**Session 1 - First client connection:**
```bash
./echo_client 192.168.0.10 3000
Transmit: 
Hello from first client
Receive: 
Hello from first client
Transmit: 
Test message one
Receive:
Test message one
Transmit:
[Ctrl-D to exit]
```

**Session 2 - Concurrent second connection (open new terminal on VM2):**
```bash
./echo_client 192.168.0.10 3000
Transmit:
Second client message
Receive:
Second client message
Transmit:
[Ctrl-D to exit]
```

**Expected Output:**
✅ Both clients can send messages simultaneously  
✅ Server echoes back without delay  
✅ No message mixing between clients

**Process Verification (on VM1 during client connections):**
```bash
ps -a | grep echo
```

**Expected:** 
- 1 parent echo_server process
- 1-2 child processes (one per active client)

**Connection Verification:**
```bash
netstat -t | grep 3000
```

**Expected:** 
```
tcp  ESTABLISHED 192.168.0.10:3000  192.168.0.20:xxxxx
```

**Wireshark Capture (on VM1):**

**3-Way TCP Handshake (Connection Establishment):**
```
Packet 1: SYN (Client → Server)
Packet 2: SYN-ACK (Server → Client)
Packet 3: ACK (Client → Server)
```

**Connection Termination (Client Ctrl-D):**
```
Packet 1: FIN (Client → Server)
Packet 2: ACK (Server → Client)
Packet 3: FIN (Server → Client)
Packet 4: ACK (Client → Server)
```

**Screenshots needed:**
1. Echo server running on VM1
2. Two concurrent clients on VM2 with different messages
3. ps -a showing parent + child processes
4. netstat -t showing established connections
5. Wireshark: 3-way handshake
6. Wireshark: 4-way termination

---

### 2.2 Hello Server (Single Connection)

**Program Files:**
- `hello_server.c` - Sends greeting message
- `hello_client.c` - Receives and displays message

**Compilation:**
```bash
gcc -o hello_server hello_server.c
gcc -o hello_client hello_client.c
```

**Testing - VM1:**
```bash
./hello_server 3001
```

**Testing - VM2:**
```bash
./hello_client 192.168.0.10 3001
```

**Expected Output on VM2:**
```
Receive:
Hello from TCP server!
Connection terminated by server (read returned 0).
```

**Screenshots needed:**
1. Hello server output on VM1
2. Hello client receiving message on VM2
3. Message displayed correctly

---

### 2.3 TCP File Download

**Program Files:**
- `tcp_file_server.c` - Sends file in chunks (max 99 bytes + type byte)
- `tcp_file_client.c` - Receives and saves file

**Compilation:**
```bash
gcc -o tcp_file_server tcp_file_server.c
gcc -o tcp_file_client tcp_file_client.c
```

**Create test file on VM1:**
```bash
# testfile.txt should be >100 bytes (already provided in repo)
wc -c testfile.txt  # Verify size > 100
```

**Testing - VM1 (Server):**
```bash
./tcp_file_server 3002
```

**Testing - VM2 (Client):**

**Successful Download:**
```bash
./tcp_file_client 192.168.0.10 3002
Enter filename to download: testfile.txt
# Wait for download...
# Verify file received
cat testfile.txt
```

**Expected:** File contents displayed

**Error Case - Non-existent file:**
```bash
./tcp_file_client 192.168.0.10 3002
Enter filename to download: nonexistent.txt
Error: Error: file not found or cannot be opened
```

**File Verification:**
```bash
# On VM2 after download:
diff testfile.txt original_file.txt  # Should show no differences
```

**Code Flow Explanation:**
```
Server sends:
- First byte: 'D' (data) or 'E' (error)
- Remaining bytes: file data (up to 99 bytes) or error message

Example for testfile.txt (250 bytes):
- Packet 1: 1 + 99 = 100 bytes total, type='D'
- Packet 2: 1 + 99 = 100 bytes total, type='D'  
- Packet 3: 1 + 52 = 53 bytes total, type='D'
```

**Screenshots needed:**
1. File size verification (>100 bytes)
2. tcp_file_server running on VM1
3. Successful file download on VM2
4. Error message for non-existent file
5. Downloaded file contents verification

---

## Part 3: UDP Applications

### 3.1 UDP Time Service

**Program Files:**
- `time_server.c` - Iterative UDP server (connectionless)
- `time_client.c` - UDP client requesting time

**Compilation:**
```bash
gcc -o time_server time_server.c
gcc -o time_client time_client.c
```

**Testing - VM1 (Server):**
```bash
./time_server 3003
```

**Testing - VM2 (Client):**
```bash
./time_client 192.168.0.10 3003
```

**Expected Output on VM2:**
```
Mon Mar 17 14:30:45 2026
```
(Current system date/time from VM1)

**UDP vs TCP Discussion:**
- **No 3-way handshake:** Only 2 packets (request + response)
- **Stateless:** Server doesn't maintain connection state
- **Fast:** Minimal overhead compared to TCP
- **Appropriate for time:** One-shot query, occasional packet loss acceptable

**Wireshark Capture (on VM1):**

**Packet 1 (Client → Server):**
```
- Source Port: Random ephemeral port (e.g., 54321)
- Destination Port: 3003
- Payload: "Any Message \n" (from client MSG define)
```

**Packet 2 (Server → Client):**
```
- Source Port: 3003
- Destination Port: Previous source port from packet 1
- Payload: Current time string (e.g., "Mon Mar 17 14:30:45 2026\n")
```

**Key Observation:** 
- Total 2 UDP packets (request ignored as dummy, response returned)
- No connection state maintained
- Very fast response

**Screenshots needed:**
1. UDP time server running on VM1
2. UDP time client output showing current time on VM2
3. Wireshark: 2 UDP packets (request + response)
4. Payload details showing request and time response

---

### 3.2 UDP File Download (Multiple Downloads)

**Program Files:**
- `udp_file_server.c` - Sends file chunks with PDU structure
- `udp_file_client.c` - Receives file chunks and saves

**PDU Structure:**
```c
struct pdu {
    char type;           // 'C'=command, 'D'=data, 'F'=final, 'E'=error
    char data[100];      // File data or message
};
```

**Compilation:**
```bash
gcc -o udp_file_server udp_file_server.c
gcc -o udp_file_client udp_file_client.c
```

**Testing - VM1 (Server):**
```bash
./udp_file_server 3004
```

**Testing - VM2 (Client - Multiple Downloads):**
```bash
./udp_file_client 192.168.0.10 3004
```

**Session Example:**
```
Enter filename (or 'quit'): testfile.txt
Downloaded successfully: testfile.txt
Enter filename (or 'quit'): another_file.txt
Downloaded successfully: another_file.txt
Enter filename (or 'quit'): nonexistent.txt
Error: Error: file not found
Enter filename (or 'quit'): quit
```

**Code Flow:**
```
Client sends:
- Type: 'C' (command request)
- Data: filename

Server responds (if file found):
- Type: 'D' (data chunk) for each chunk
- Type: 'F' (final chunk) for last chunk
- Data: file bytes (up to 100 bytes per chunk)

Server responds (if error):
- Type: 'E' (error)
- Data: error message
```

**File Transfer Example (testfile.txt = 900 bytes):**
```
Request: type='C', data="testfile.txt"

Response packets:
- Packet 1: type='D', 100 bytes data
- Packet 2: type='D', 100 bytes data
- Packet 3: type='D', 100 bytes data
- Packet 4: type='D', 100 bytes data
- Packet 5: type='D', 100 bytes data
- Packet 6: type='D', 100 bytes data
- Packet 7: type='D', 100 bytes data
- Packet 8: type='D', 100 bytes data
- Packet 9: type='F', 100 bytes (final chunk)

Client stops when type='F' received
```

**Wireshark Observations:**
- Multiple UDP packets for single file (unlike TCP connection)
- Each packet carries at most 101 bytes (1 type + 100 data)
- Connectionless: each packet is independent
- Potential for packet loss (acceptable for demonstration)

**Screenshots needed:**
1. UDP file server running on VM1
2. Multiple file downloads on VM2
3. Error case (non-existent file)
4. Downloaded files verified with checksums
5. Wireshark: Multiple UDP packets showing file transfer

---

## Verification Checklist - All Programs

### Compilation Status
- [ ] echo_server compiles without errors
- [ ] echo_client compiles without errors  
- [ ] hello_server compiles without errors
- [ ] hello_client compiles without errors
- [ ] tcp_file_server compiles without errors
- [ ] tcp_file_client compiles without errors
- [ ] time_server compiles without errors
- [ ] time_client compiles without errors
- [ ] udp_file_server compiles without errors
- [ ] udp_file_client compiles without errors

### Runtime Functionality
- [ ] Echo server handles concurrent connections (fork works)
- [ ] Hello server sends greeting (connection closed by server)
- [ ] TCP file download succeeds (>100 byte file)
- [ ] TCP file download error handling works
- [ ] UDP time service returns current time
- [ ] UDP file download handles multiple requests
- [ ] UDP file download error handling works

### Network Requirements Met
- [ ] TCP 3-way handshake visible in Wireshark
- [ ] TCP 4-way termination visible in Wireshark
- [ ] UDP packets minimal (no handshake)
- [ ] All network traffic observed and documented

### Documentation Requirements
- [ ] All 10 C source files provided
- [ ] Makefile for compilation
- [ ] README with complete instructions
- [ ] Test file (testfile.txt) >100 bytes
- [ ] Screenshots of all demonstrations
- [ ] Wireshark captures with packet details
- [ ] Answers to all project questions
- [ ] Report explaining code and network behavior

---

## Exam Preparation Topics (March 27, 2026)

Study these concepts for the exam:

1. **TCP 3-way Handshake:** SYN → SYN-ACK → ACK
2. **TCP 4-way Termination:** FIN → ACK → FIN → ACK
3. **TCP vs UDP:**
   - Connection-oriented vs connectionless
   - Reliable delivery vs best-effort
   - Order preservation vs no guarantees
   - When to use each protocol

4. **Socket Programming:**
   - `socket()` - create socket
   - `bind()` - bind to port
   - `listen()` - listen for connections (TCP)
   - `accept()` - accept incoming connection (TCP)
   - `connect()` - initiate connection (TCP/UDP)
   - `send/write()` - send data
   - `recv/read()` - receive data
   - `close()` - close socket

5. **Concurrent Servers:**
   - `fork()` - create child process
   - Signal handlers for cleanup
   - Wait3/waitpid for child termination

6. **UDP Specifics:**
   - `sendto/recvfrom` for connectionless communication
   - PDU (Protocol Data Unit) structure
   - No connection state
   - Potential packet loss

7. **Wireshark Analysis:**
   - Packet dissection
   - Protocol fields (Ethernet, IP, TCP, UDP, ICMP)
   - MAC addresses and IP addresses
   - Port numbers and protocol numbers
   - Sequence/acknowledgment numbers

---

## Final Submission Checklist

- [ ] All 10 programs compile on Ubuntu without warnings/errors
- [ ] All programs execute according to requirements
- [ ] Wireshark captures show all required packet information
- [ ] Screenshots of each program execution included
- [ ] Source code appendix with all C files
- [ ] Test results documented
- [ ] Report answers all project questions
- [ ] PDF report ready for submission (March 29)

---

**Notes:**
- Compilation on Windows will fail (no sys/socket.h) - must compile on Linux
- All testing must occur on Ubuntu 20.04.1 VMs
- Wireshark must capture on the bridged adapter (enp0s3)
- Update compressed zip after successful Linux testing
- Keep all screenshots for report documentation

**Good luck on the exam and project submission!**
