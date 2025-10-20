#include "chat_client.hpp"
#include <asio.hpp>
#include <iostream>
#include <thread>

using asio::ip::tcp;

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: chat_client <host> <port> <username>\n";
        return 1;
    }

    try {
        asio::io_context io_context;
        tcp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(argv[1], argv[2]);
        ChatClient client(io_context, endpoints, argv[3]);

        std::thread io_thread([&io_context]() { io_context.run(); });

        std::string line;
        while (std::getline(std::cin, line)) {
            if (line == "/quit") break;
            Message msg{"message", argv[3], line};
            client.write(msg.to_json());
        }

        client.close();
        io_thread.join();
    } catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }

    return 0;
}
