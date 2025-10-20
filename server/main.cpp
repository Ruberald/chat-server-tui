#include "chat_server.hpp"
#include <asio.hpp>
#include <iostream>

int main() {
    try {
        asio::io_context io_context;
        ChatServer server(io_context, 9000);

        std::cout << "Chat server running on port 9000...\n";
        server.start_accept();
        io_context.run();
    } catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

