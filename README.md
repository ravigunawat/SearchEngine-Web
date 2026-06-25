# High Performance Search Server

Concurrent multi-client search server built in C++ 
using TCP socket programming.

## Features
- Handles multiple simultaneous client connections
- Keyword indexing for fast query execution
- TCP socket-based client-server communication
- Multi-threaded architecture for high concurrency

## Tech Stack
C++, Socket Programming, TCP/IP, Multi-threading, Linux

## Architecture
The server uses a multi-threaded architecture where each 
client connection is handled by a separate thread. A central 
keyword index stores searchable data in memory for fast lookup. 
The TCP socket layer manages client connections, data 
transmission, and graceful disconnections.

## How to Run
```bash
g++ -o server server.cpp -lpthread
./server
```

## What I Learned
- Low-level network programming in C++
- Concurrent programming with threads
- Client-server architecture design
- Socket programming (TCP/IP)
