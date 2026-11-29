# Computer Networks — Assignment 1
## TCP Socket Programming in C++17

This repository contains the group's C++ TCP socket-programming work for Computer Networks Assignment 1. It includes tutorial examples, a multi-user chat server/client, web-server files, screenshots, and bonus-task documentation.

## Repository structure

```text
Network-Programming-in-C-/
├── src/
│   ├── chat_client.cpp
│   ├── chat_server.cpp
│   ├── daytime_server.cpp
│   ├── echo_client.cpp
│   ├── echo_server.cpp
│   ├── frame_client.cpp
│   ├── frame_server.cpp
│   ├── net.hpp
│   ├── thread_server.cpp
│   ├── web_server.cpp
│   └── www/
│       ├── index.html
│       ├── about.html
│       └── style.css
├── screenshots/
├── bonus/
│   └── CRASH_EXPLANATION.md
├── report/
└── README.md
```

Use the versions inside `src/` when building the applications. The repository currently also contains older copies of `chat_server.cpp` and `net.hpp` at its root.

## Requirements and tools

- C++17 and TCP sockets.
- MinGW-w64 on Windows (link Winsock using `-lws2_32`).
- POSIX sockets on Linux.
- `net.hpp` provides the platform-specific socket setup and common socket helpers.
- The chat server uses one event-loop thread with `select()`; the chat client uses a main input thread and a receiving thread.

## Build and run the chat system

Open a terminal in the repository's `src/` directory.

### Windows — MinGW-w64

Build the server:

```powershell
g++ -std=c++17 -Wall -Wextra -pthread chat_server.cpp -o chat_server.exe -lws2_32
```

Build the client:

```powershell
g++ -std=c++17 -Wall -Wextra -pthread chat_client.cpp -o chat_client.exe -lws2_32
```

Start the server in Terminal 1:

```powershell
.\chat_server.exe 6000
```

Start a client in each additional terminal:

```powershell
.\chat_client.exe 127.0.0.1 6000
```

Run multiple client instances to test simultaneous users. For computers on the same LAN, replace `127.0.0.1` with the server computer's IPv4 address and allow TCP port 6000 through Windows Firewall on a private network.

### Linux

Build the server:

```bash
g++ -std=c++17 -Wall -Wextra -pthread -o chat_server chat_server.cpp
```

Build the client:

```bash
g++ -std=c++17 -Wall -Wextra -pthread -o chat_client chat_client.cpp
```

Run the server and clients:

```bash
./chat_server 6000
./chat_client 127.0.0.1 6000
```

These Linux commands document the intended build. A Linux build/runtime test has not been completed because the group currently has Windows computers only.

## Chat protocol

Each client sends text commands or chat messages as newline-terminated text lines.

| Command | Purpose |
|---|---|
| `/nick NAME` | Change the user's name |
| `/who` | Display connected users |
| `/quit` | Leave the chat |

The server broadcasts chat messages to the other connected clients and sends join/leave and error notifications. The assignment specifies a maximum of 60 clients and a maximum input line length of 1024 bytes.

## Other program ports

| Program | Port / arguments |
|---|---|
| Daytime server | `1313` |
| Echo server | `5000` |
| Framing server | `5001` |
| Web server | `8080 www` |
| Thread server | `5000` |
| Chat server | `6000` |

Compile each application separately because each source file has its own `main()`. On Windows, link Winsock by adding `-lws2_32`. For applications using C++ threads, use a MinGW-w64 POSIX-thread build and `-pthread`.

## Chat testing record

The group reports successful Windows-local testing of these chat features:

- Message broadcasting between clients.
- Three simultaneous clients.
- `/nick`, `/who`, duplicate-name rejection, and `/quit`.
- Split TCP line handling (R9).
- Incoming messages displayed while the user is typing (R10).

**Cross-platform status:** Windows/Linux runtime communication remains unverified. The inspected chat application files use the shared `net.hpp` interface and do not contain application-level `#ifdef` blocks, but Linux compilation/runtime testing is still outstanding.

Screenshots are stored in [`screenshots/`](screenshots/). The report draft is in [`report/Assignment1_Report.md`](report/Assignment1_Report.md).

## Bonus task

The current bonus explanation is available at [`bonus/CRASH_EXPLANATION.md`](bonus/CRASH_EXPLANATION.md). The actual runnable crash/resource-exhaustion script should also be placed in `bonus/` before final submission.

## Remaining repository checks

The audit found that the Tutorial 1–3 client/portable-layer files listed in the group plan (`hello.cpp`, `daytime_client.cpp`, `daytime_server2.cpp`, and `daytime_client2.cpp`) are not currently present in `src/`. Collect and upload them if they were implemented. Also upload the runnable bonus script and retain genuine screenshots for each required test.

## Team contributions

Add the full names of all five members and confirm their final file/test contributions before submission.
