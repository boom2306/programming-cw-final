## Overview
This project implements a secure remote connection system between employees and a company server. It features a C++ client-server architecture designed to protect data through encryption while allowing multiple authorized users to interact with the server simultaneously.

## Project Structure
- **`server.cpp`**: The main server application that manages connections, authentication, and multi-threaded request handling.
- **`client.cpp`**: The client application used by employees to securely connect and send commands to the server.
- **`users.txt`**: A local database file storing usernames, passwords, and assigned access levels for authentication.

## Tech Stack
- **Language**: C/C++
- **Environment**: Linux-based system
- **Protocol**: TCP (Transmission Control Protocol) for reliable data transfer
- **Concurrency**: Multi-threading for simultaneous client support
- **Security**: Symmetric XOR encryption with a Pre-Shared Key (PSK)

## User Access Levels
The system enforces three tiers of access control to ensure data integrity:

* **Entry Level**: Can execute basic commands (e.g., `ls`) and read files. They cannot copy, edit, move, or delete files.
* **Medium Level**: Can execute basic commands, read, copy, and edit files, but are restricted from deleting files.
* **Top Level**: Full administrative access, including the ability to upload and download files, plus all privileges of lower levels.

## Installation & Running

### Prerequisites
- A Linux environment.
- GCC compiler installed.

### Compilation
Use the following commands in your terminal to compile the source files:
- **Server**: `g++ server.cpp -o server -pthread`
- **Client**: `g++ client.cpp -o client`

### Execution
1.  **Prepare Credentials**: Ensure `users.txt` is in the server directory with the format: `username password level`.
2.  **Start the Server**:
    ```bash
    ./server
    ```
3.  **Start the Client**: Open a new terminal and run:
    ```bash
    ./client
    ```
4.  **Login**: Enter your credentials when prompted to establish a secure session.
