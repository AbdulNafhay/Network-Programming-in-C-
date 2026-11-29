# Computer Networks — Assignment 1
## TCP Socket Programming in C++17

**Institute:** Institute of Space Technology  
**Course:** Computer Networks  
**Instructor:** Faran Mahmood  
**Group:** [Insert group number]  
**Batch / Section:** [Insert batch / section]  
**Submission date:** [Insert date]

### Group members

| Member | Name | Registration number |
|---|---|---|
| 1 | Sadut Fatima | 251201045 |
| 2 | Ali Raza Afzal | 251201007 |
| 3 | Menahil | 251201051 |
| 4 | Haleema | 251201016 |
| 5 | Abdul Nafhay | 251201029 |

## Assignment requirements

The supplied Assignment 1 brief requires the group to run the server/client examples and save screenshots, attempt the multi-user chat system, and upload the code/report to a public GitHub repository. The bonus asks for a script or code that crashes the supplied daytime or web server.

## Repository additions

The following files were added to `src/` from the supplied manual's Tutorial 1–3 procedures:

- `hello.cpp` — compiler/platform check.
- `daytime_client.cpp` — initial daytime client.
- `daytime_server2.cpp` — portable daytime server using `net.hpp`.
- `daytime_client2.cpp` — portable daytime client using `net.hpp`.
- `CMakeLists.txt` — CMake build configuration for the available programs.

The repository also includes `bonus/crash_web_server_local.ps1`, a localhost-only resource-exhaustion demonstration script. It must be run and its observed result recorded before claiming that the bonus server-crash requirement has been demonstrated.

## Chat integration status

Member 5 reports successful Windows-local tests for message broadcasting, three simultaneous clients, `/nick`, `/who`, duplicate-name rejection, `/quit`, split-line handling (R9), and incoming messages while typing (R10).

The chat application source files use the shared `net.hpp` interface and contain no application-level `#ifdef` blocks on inspection. A Linux compile/runtime test and Windows-to-Linux communication test were not performed because the group only had Windows computers. Do not mark that runtime test as passed.

## Screenshots and final report

Insert genuine tutorial and chat screenshots in the repository's `screenshots/` directory and in the corresponding screenshot spaces in the Word report. Fill in the group number, batch/section, submission date, and final test observations.

The complete formatted Word report is prepared as `IST_Computer_Networks_Assignment_1_Report.docx`. Upload that file into this `report/` folder before final submission.

## Final checks

- [ ] Compile and run the newly added Tutorial 1–3 examples on Windows.
- [ ] Add actual screenshots for each tutorial output.
- [ ] Add the chat integration screenshots, including R9 and R10.
- [ ] Run the local bonus script and record what actually happened.
- [ ] Keep Linux runtime testing marked unverified unless it is performed.
- [ ] Upload the final Word report to the public repository.
- [ ] Confirm all repository files and links are accessible.
