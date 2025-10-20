#pragma once
#include <asio.hpp>
#include <deque>
#include <string>

#include <chat_message.hpp>

class ChatClient {
public:
    ChatClient(asio::io_context& io_context,
            const asio::ip::tcp::resolver::results_type& endpoints,
            std::string username);

    void write(const std::string& msg);
    void close();

private:
    void connect(const asio::ip::tcp::resolver::results_type& endpoints);
    void do_read();
    void do_write();

    asio::io_context& io_context_;
    asio::ip::tcp::socket socket_;
    std::string read_buffer_;
    std::deque<std::string> write_msgs_;
    std::string username_;
};

