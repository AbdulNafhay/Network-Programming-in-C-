cmake_minimum_required(VERSION 3.16)
project(NetworkProgrammingAssignment1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Threads REQUIRED)
set(PROGRAMS
    hello
    daytime_server daytime_client daytime_server2 daytime_client2
    echo_server echo_client
    web_server
    frame_server frame_client
    thread_server
    chat_server chat_client
)
foreach(program IN LISTS PROGRAMS)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${program}.cpp")
        add_executable(${program} ${program}.cpp)
        target_link_libraries(${program} PRIVATE Threads::Threads)
        if(WIN32)
            target_link_libraries(${program} PRIVATE ws2_32)
        endif()
        if(MSVC)
            target_compile_options(${program} PRIVATE /W4)
        else()
            target_compile_options(${program} PRIVATE -Wall -Wextra)
        endif()
    endif()
endforeach()
