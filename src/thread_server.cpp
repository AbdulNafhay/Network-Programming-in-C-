// thread_server.cpp
// Tutorial 8: one std::thread per client using net.hpp
#include <atomic>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include "net.hpp"

static std::mutex g_io_mutex;
static std::atomic<int> g_active_clients{0};

static void handle_client(net::Socket client, std::string who) {
    int active = ++g_active_clients;
    {
        std::lock_guard<std::mutex> lock(g_io_mutex);
        std::cout << "Client " << who << " connected. Active clients: " << active << "\n";
    }

    char buf[1024];
    for (;;) {
        long long n = net::recv_some(client.get(), buf, sizeof buf);
        if (n <= 0) break;
        if (!net::send_all(client.get(), buf, static_cast<size_t>(n))) break;
    }

    int remaining = --g_active_clients;
    {
        std::lock_guard<std::mutex> lock(g_io_mutex);
        std::cout << "Client " << who << " disconnected. Active clients: " << remaining << "\n";
    }
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "5000";
    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        {
            std::lock_guard<std::mutex> lock(g_io_mutex);
            std::cout << "Thread echo server on port " << port << "\n";
        }

        for (;;) {
            sockaddr_storage peer{};
            socklen_t peer_len = sizeof peer;
            net::Socket client(accept(listener.get(),
                                    reinterpret_cast<sockaddr*>(&peer),
                                    &peer_len));
            if (!client.valid()) continue;

            std::string who = net::peer_name(reinterpret_cast<sockaddr*>(&peer), peer_len);
            std::thread(handle_client, std::move(client), std::move(who)).detach();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}