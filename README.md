# C Socket TCP Rock-Paper-Scissors

A robust, multi-client Rock-Paper-Scissors game written in C using POSIX sockets. 

This project demonstrates secure network programming practices, moving beyond basic socket tutorials to implement a custom length-prefixed protocol and bulletproof error handling.

## Features
* **Length-Prefixed Framing:** Solves the TCP stream boundary problem. Variables and strings are sent with a 4-byte network-byte-order header dictating their length, preventing desynchronization.
* **Robust Partial Reads:** Implements custom `recv_all` and `send_all` wrappers to handle partial TCP transmissions and prevent data corruption.
* **Security & Memory Safety:** Strict bounds checking prevents buffer overflow attacks. Incoming payloads larger than the buffer size trigger an immediate, safe connection drop.
* **Graceful Degradation:** Utilizes the `goto cleanup` pattern to ensure all file descriptors (sockets) are safely closed if a client abruptly disconnects midway through a game.

## Compilation

The project uses a shared utility file (`net_utils.c`) for network operations. Compile the server and client separately:


# Compile the server
gcc server.c net_utils.c -o rpsServer

# Compile the client
gcc client.c net_utils.c -o rpsClient

How to Play

    Start the Server

    The server requires an IP address to bind to. Use localhost for testing.
    Bash

    ./rpsServer 127.0.0.1


2. **Connect Client 1**  
   Open a second terminal and connect to the server's IP.
   ```bash
   ./rpsClient 127.0.0.1

    Connect Client 2

    Open a third terminal and connect.
    Bash

    ./rpsClient 127.0.0.1


Once both clients are connected, the game will prompt you for your moves. The server calculates the winner, distributes the results, and safely closes the connections.