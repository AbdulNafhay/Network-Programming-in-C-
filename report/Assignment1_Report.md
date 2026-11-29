# Institute of Space Technology
## Computer Networks — Assignment 1
### TCP Socket Programming in C++17

**Group:** [Enter group number]  
**Batch/Section:** [Enter batch/section]  
**Instructor:** [Enter instructor name]  
**Submission date:** [Enter submission date]

### Group members

| Member | Assigned responsibility | Name |
|---|---|---|
| 1 | Setup, daytime examples, portable socket layer | [Enter name] |
| 2 | Echo, framing, and threaded-server examples | [Enter name] |
| 3 | Web server and bonus task | [Enter name] |
| 4 | Multi-user chat server | [Enter name] |
| 5 | Multi-user chat client, integration testing, README and GitHub packaging | [Enter name] |

---

## 1. Introduction

This assignment applies C++ network-programming concepts by building TCP client/server applications. The work progresses from basic socket communication to echo and web servers, message framing, concurrent client handling, and a multi-user chat system. The source code is organized for Windows and Linux through a shared socket helper header, `net.hpp`.

## 2. Objectives

- Understand the TCP socket communication cycle.
- Build and test client/server applications in C++.
- Use a shared portable socket layer for platform-specific socket operations.
- Handle multiple clients using threads or `select()`.
- Implement a multi-user chat application with text commands.
- Record test evidence and publish the project in a public GitHub repository.

## 3. Development environment

| Item | Environment |
|---|---|
| Operating system used for reported local tests | Windows |
| Compiler | MinGW-w64 g++ |
| Language standard | C++17 |
| Network protocol | TCP |
| Shared socket interface | `src/net.hpp` |
| Repository | https://github.com/AbdulNafhay/Network-Programming-in-C- |

The group had Windows computers available for local testing. A Linux computer was not available, so cross-platform runtime communication could not be verified during this testing round.

## 4. Implementation overview

The repository currently contains these main source files:

| Source file | Purpose |
|---|---|
| `src/daytime_server.cpp` | Sends a date/time response to a connecting client |
| `src/echo_server.cpp` and `src/echo_client.cpp` | Sends received text back to the client |
| `src/frame_server.cpp` and `src/frame_client.cpp` | Demonstrates length-prefixed TCP messages |
| `src/thread_server.cpp` | Demonstrates serving clients using threads |
| `src/web_server.cpp` | Serves web content from the `www/` directory |
| `src/chat_server.cpp` | Manages multiple chat users with `select()` |
| `src/chat_client.cpp` | Sends user input and receives server messages using two threads |
| `src/net.hpp` | Shared Windows/Linux socket wrapper |

The repository includes the web files `index.html`, `about.html`, and `style.css` under `src/www/`.

**Repository completeness note:** At the time of this report draft, the repository audit did not find `hello.cpp`, `daytime_client.cpp`, `daytime_server2.cpp`, or `daytime_client2.cpp` in `src/`. Collect these from the responsible group member and upload them if they were implemented.

## 5. Multi-user chat system

### 5.1 Server design

The chat server uses a single event-loop thread and `select()` to monitor the listening socket and connected clients. It stores a separate input buffer for each client so that partial TCP lines can be retained until a newline arrives. It supports up to 60 clients as specified in the assignment.

### 5.2 Client design

The chat client uses two threads:

- The main thread reads lines from the keyboard and sends them to the server.
- A receiving thread continuously reads server data and displays incoming messages.

The client and server use the newline-delimited text protocol described in the assignment.

### 5.3 Chat commands

| Command | Expected behavior |
|---|---|
| `/nick NAME` | Requests a username change |
| `/who` | Requests the connected-user list |
| `/quit` | Requests disconnection |

Normal text messages are sent to the server for broadcasting to the other connected users.

## 6. Chat integration testing

The following results are based on the group's Windows-local test runs as reported during integration.

| Requirement / test | Result |
|---|---|
| Multiple clients communicate at the same time | Passed — three clients tested |
| Messages are broadcast to other clients | Passed |
| `/nick` command | Passed |
| `/who` command | Passed |
| Duplicate username is rejected | Passed |
| `/quit` command | Passed |
| Split TCP line is handled as one message (R9) | Passed |
| Incoming data is displayed while the user is typing (R10) | Passed |
| Windows/Linux runtime test | Not performed — Linux/WSL environment unavailable |

Store genuine screenshots of the corresponding test runs in the repository's `screenshots/` directory. Only treat an item as demonstrated when matching evidence is available.

## 7. Portability and R11

The chat application files use the functions and types provided by `net.hpp`; platform-specific socket setup is kept in that shared header. The inspected chat application files do not contain application-level `#ifdef` blocks.

This satisfies the source-organization condition of R11 on inspection. However, because the group only had Windows computers, a Linux compilation and Windows-to-Linux runtime communication test remains unverified. This limitation should be stated honestly in the final submission.

## 8. Bonus task

The repository contains `bonus/CRASH_EXPLANATION.md`, which describes a connection/resource-exhaustion demonstration against the web server. The actual runnable script was not present in the repository at the time of this audit. Upload the script and retain its genuine execution evidence before treating the bonus deliverable as complete.

## 9. GitHub organization

The project is published in a public GitHub repository:

https://github.com/AbdulNafhay/Network-Programming-in-C-

The repository includes source files, web content, screenshots, a README, and a bonus explanation. The final packaging stage must also include the missing tutorial files identified in Section 4, the runnable bonus script, and this completed report.

## 10. Conclusion

Through this assignment, the group practiced TCP socket programming in C++, including client/server communication, message framing, and handling multiple connections. The chat application was integrated and its main local Windows features were tested, including communication among three clients, chat commands, split-line handling, and receiving messages while typing. The shared `net.hpp` keeps platform-specific socket operations separate from the chat application code. A Linux runtime test could not be performed because only Windows computers were available. The remaining repository files and test evidence should be checked and completed before final submission.

---

## Final details to complete before submission

- Replace the cover-page placeholders with the actual group details and member names.
- Add or confirm all Tutorial 1–3 source files.
- Upload the runnable bonus script.
- Insert or link the actual screenshots for each reported test.
- Perform the Linux runtime test when a Linux/WSL environment becomes available, or clearly retain the limitation above.
- Recheck the final public repository after all group members' last uploads.
