# UDP Client-Server File Transfer Tool (C)

## Description
This project implements a simple UDP-based client and server application in C. The client can send commands to the server to perform file operations remotely. Specifically, the system supports listing files on the server, downloading files from the server, uploading files to the server, deleting files on the server, and exiting the session. All communication is done over UDP, demonstrating how a connectionless protocol can be used for reliable file transfer with a custom acknowledgment strategy.

## Features
- List files on the server (`ls`)
- Download a file from the server (`get <filename>`)
- Upload a file to the server (`put <filename>`)
- Delete a file on the server (`delete <filename>`)
- Exit the session (`exit`)

## Technologies Used
- **Language:** C
- **Libraries:** POSIX/Berkeley Sockets API (`<sys/socket.h>`, `<netinet/in.h>`, `<arpa/inet.h>`, `<netdb.h>`)
- **Tools:** GCC Compiler, Linux Environment

## How to Build
```bash
gcc udp_server-1.c -o udpserver
gcc udp_client-1.c -o udpclient
```

## How to Run
1. Start the server first:
   ```bash
   ./udpserver 5000
   ```
2. Then start the client (in another terminal or computer):
   ```bash
   ./udpclient localhost 5000
   ```

## Example Commands
```
ls
get sample.txt
put upload.txt
delete old.txt
exit
```

## Project Purpose and Value
This project demonstrates how to build a **custom reliable file transfer protocol** on top of UDP by implementing acknowledgment messages manually. It highlights the contrast between UDP (fast, connectionless) and TCP (reliable, connection-oriented), offering hands-on learning in socket programming, data integrity, and protocol design. It’s a valuable educational tool for understanding low-level network communication in C.

## Author
Developed by Majed Zamzami
