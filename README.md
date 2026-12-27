# Computer Networks Lab (CN-Lab)

All 8 Computer Networks lab programs in simple, Ubuntu-compatible C++ (11 source files total), plus 2 NS2 simulation programs (4 files total).

## Programs Index

| No. | Program Name | Folder / Files | Memory Trick |
| --- | --- | --- | --- |
| 1 | Sorting of Frames – Bubble Sort | [01-Bubble-Sort-Frames/program1.cpp](01-Bubble-Sort-Frames/program1.cpp) | Divide -> Number -> Shuffle -> Sort -> Reconstruct |
| 2 | Error Detection using CRC-CCITT (16-bit) | [02-CRC-CCITT/program2.cpp](02-CRC-CCITT/program2.cpp) | Append zeros -> Divide using XOR -> Attach remainder -> Check remainder |
| 3 | Shortest Path using Bellman-Ford Algorithm | [03-Bellman-Ford/program3.cpp](03-Bellman-Ford/program3.cpp) | Initialize -> Relax `n-1` times -> Print distances |
| 4 | TCP Client-Server File Transfer | [04-TCP-File-Transfer/TCPServer.cpp](04-TCP-File-Transfer/TCPServer.cpp), [04-TCP-File-Transfer/TCPClient.cpp](04-TCP-File-Transfer/TCPClient.cpp) | Server: Socket -> Bind -> Listen -> Accept -> Read & Send; Client: Socket -> Connect -> Send filename -> Receive |
| 5 | UDP Datagram Socket Programming | [05-UDP-Datagram/UDPServer.cpp](05-UDP-Datagram/UDPServer.cpp), [05-UDP-Datagram/UDPClient.cpp](05-UDP-Datagram/UDPClient.cpp) | Server: Socket -> Bind -> Receive request -> `sendto()`; Client: Socket -> Send request -> `recvfrom()` |
| 6 | RSA Algorithm – Encryption and Decryption | [06-RSA/program6.cpp](06-RSA/program6.cpp) | Choose keys (`p=3, q=11, n=33, e=3, d=7`) -> Encrypt -> Decrypt |
| 7 | Congestion Control – Leaky Bucket & Token Bucket | [07-Leaky-and-Token-Bucket/leaky.cpp](07-Leaky-and-Token-Bucket/leaky.cpp), [07-Leaky-and-Token-Bucket/token.cpp](07-Leaky-and-Token-Bucket/token.cpp) | Leaky: fixed output rate; Token: tokens generated at fixed rate |
| 8 | Random Early Detection (RED) | [08-RED-Congestion-Control/program8.cpp](08-RED-Congestion-Control/program8.cpp) | Below min -> Accept; Between -> Random accept/drop; At/above max -> Drop |

## NS2 Simulation Programs Index

| No. | Simulation Name | Files | What AWK Counts |
| --- | --- | --- | --- |
| 1 | Three-node Point-to-Point Network | [09-NS2-Simulations/prog1.tcl](09-NS2-Simulations/prog1.tcl), [09-NS2-Simulations/drop.awk](09-NS2-Simulations/drop.awk) | Total dropped packets |
| 2 | Ping Transmission over a Six-node Network | [09-NS2-Simulations/prog2.tcl](09-NS2-Simulations/prog2.tcl), [09-NS2-Simulations/pingdrop.awk](09-NS2-Simulations/pingdrop.awk) | Dropped ping packets only |

---

## Compile & Run Instructions (Ubuntu)

### Program 1: Sorting of Frames – Bubble Sort
```bash
cd 01-Bubble-Sort-Frames
g++ program1.cpp -o program1
./program1
```
**Sample Input:**
```
COMPUTER NETWORKS
4
```

### Program 2: Error Detection using CRC-CCITT (16-bit)
```bash
cd 02-CRC-CCITT
g++ program2.cpp -o program2
./program2
```
**Generator polynomial (17-bit):** `10001000000100001`  
**Sample Input:** key `10001000000100001`, data `1011`, then re-enter the printed encoded data to verify error-free transmission.

### Program 3: Shortest Path using Bellman-Ford Algorithm
```bash
cd 03-Bellman-Ford
g++ program3.cpp -o program3
./program3
```
**Sample Input:**
```
4
0 5 10 0
0 0 3 8
0 0 0 2
0 0 0 0
1
```

### Program 4: TCP Client-Server File Transfer
```bash
cd 04-TCP-File-Transfer
g++ TCPServer.cpp -o server
g++ TCPClient.cpp -o client
```
Run in two terminals (keep a file such as `sample.txt` in the server's working directory):
- Terminal 1: `./server`
- Terminal 2: `./client` (enter `sample.txt`)

### Program 5: UDP Datagram Socket Programming
```bash
cd 05-UDP-Datagram
g++ UDPServer.cpp -o server
g++ UDPClient.cpp -o client
```
Run in two terminals:
- Terminal 1: `./server`
- Terminal 2: `./client`

Type messages in the server terminal; type `exit` to stop.

### Program 6: RSA Algorithm – Encryption and Decryption
```bash
cd 06-RSA
g++ program6.cpp -o program6
./program6
```
Uses `p = 3, q = 11, n = 33, phi = 20, e = 3, d = 7`.  
**Sample Input:** `5` -> Encrypted: `26`, Decrypted: `5`.

### Program 7: Congestion Control – Leaky Bucket & Token Bucket
```bash
cd 07-Leaky-and-Token-Bucket
g++ leaky.cpp -o leaky && ./leaky
g++ token.cpp -o token && ./token
```
**Sample Input (both):**
```
10
4
4
3 5 8 2
```

### Program 8: Random Early Detection (RED)
```bash
cd 08-RED-Congestion-Control
g++ program8.cpp -o program8
./program8
```
**Sample Input:**
```
5
10
3
7
```

---

## NS2 Simulation Run Instructions

All four NS2 files are kept together in `09-NS2-Simulations/`.

### Simulation 1: Three-node Point-to-Point Network
```bash
cd 09-NS2-Simulations
ns prog1.tcl
awk -f drop.awk prog1.tr
```

### Simulation 2: Ping Transmission over a Six-node Network
```bash
cd 09-NS2-Simulations
ns prog2.tcl
awk -f pingdrop.awk prog2.tr
```

> Note: Both programs use UDP + CBR and open NAM automatically. The AWK scripts assume the traditional NS2 trace format; if the ping-drop count is unexpectedly zero, check `head prog2.tr`.
