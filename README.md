# Computer Networks — Assignment 1
## TCP Socket Programming in C++17

This public repository contains the group's Computer Networks Assignment 1 work based on the supplied Network Programming in C++ Lab Manual. It covers the tutorial programs, portable socket layer, multi-user chat system, screenshots, and bonus demonstration.

## Repository structure

```text
Network-Programming-in-C-/
├── src/
│   ├── hello.cpp
│   ├── daytime_server.cpp
│   ├── daytime_client.cpp
│   ├── daytime_server2.cpp
│   ├── daytime_client2.cpp
│   ├── net.hpp
│   ├── echo_server.cpp
│   ├── echo_client.cpp
│   ├── web_server.cpp
│   ├── frame_server.cpp
│   ├── frame_client.cpp
│   ├── thread_server.cpp
│   ├── chat_server.cpp
│   ├── chat_client.cpp
│   ├── CMakeLists.txt
│   └── www/
├── screenshots/
├── bonus/
│   ├── CRASH_EXPLANATION.md
│   └── crash_web_server_local.ps1
├── report/
│   └── Assignment1_Report.md
└── README.md
```

Use the versions inside `src/` as the primary source files. Older copies of `chat_server.cpp` and `net.hpp` also remain at the repository root for now.

## Requirements and tools

- C++17 and TCP sockets.
- MinGW-w64 g++ on Windows; link Winsock using `-lws2_32`.
- POSIX sockets on Linux.
- `net.hpp` wraps platform-specific socket setup and provides RAII socket handling, connection helpers, and complete send/receive helpers.
- The chat server uses one event-loop thread with `select()`; the chat client uses a main input thread and a receiving thread.

## Build the chat system on Windows

Open a terminal in `src/`.

Build:

```powershell
g++ -std=c++17 -Wall -Wextra -pthread chat_server.cpp -o chat_server.exe -lws2_32
g++ -std=c++17 -Wall -Wextra -pthread chat_client.cpp -o chat_client.exe -lws2_32
```

Run the server in Terminal 1:

```powershell
.\chat_server.exe 6000
```

Run a client in each additional terminal:

```powershell
.\chat_client.exe 127.0.0.1 6000
```

For computers on the same LAN, replace `127.0.0.1` with the server computer's IPv4 address and allow TCP port 6000 through Windows Firewall on a private network.

## CMake build

From the repository root:

```bash
cmake -S src -B build
cmake --build build --config Release
```

Each source file has its own `main()`, so it is built as a separate executable.

## Chat protocol

| Command | Purpose |
|---|---|
| `/nick NAME` | Change the user's name |
| `/who` | Display connected users |
| `/quit` | Leave the chat |

The chat protocol uses newline-terminated text lines. The server broadcasts messages to the other connected users and sends join/leave and error notifications.

## Chat testing record

Member 5 reports successful Windows-local testing of:
- Message broadcasting between clients.
- Three simultaneous clients.
- `/nick`, `/who`, duplicate-name rejection, and `/quit`.
- Split TCP line handling (R9).
- Incoming messages displayed while the user is typing (R10).

**R11 qualification:** The inspected chat application files use the shared `net.hpp` interface and do not contain application-level `#ifdef` blocks. Windows/Linux runtime communication and Linux compilation were not performed because the group had Windows computers only.

Add genuine screenshots for the tutorial runs and chat tests to [`screenshots/`](screenshots/).

## Bonus task

The local-only resource-exhaustion demonstration is `bonus/crash_web_server_local.ps1`. It targets `127.0.0.1`, holds a limited number of local connections open, and releases them during cleanup. Run only against the local learning server. The script demonstrates resource pressure; whether the server process actually crashes must be recorded from the observed result.

## Report

The full Word report is prepared separately as `IST_Computer_Networks_Assignment_1_Report.docx`. The repository-side report draft is [`report/Assignment1_Report.md`](report/Assignment1_Report.md). Upload the final Word document to `report/` before submission.

## Team contributions

| Member | Name | Registration number | Main responsibility |
|---|---|---|---|
| 1 | Sadut Fatima | 251201045 | Setup, daytime examples, portable socket layer |
| 2 | Ali Raza Afzal | 251201007 | Echo, framing, and threaded-server examples |
| 3 | Menahil | 251201051 | Web server and bonus task |
| 4 | Haleema | 251201016 | Multi-user chat server |
| 5 | Abdul Nafhay | 251201029 | Chat client, integration testing, README and repository packaging |

Add the group number, batch/section, instructor details, and any additional member-specific file contributions to the final report.
