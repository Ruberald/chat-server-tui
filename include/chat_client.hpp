#pragma once
#include <asio.hpp>
#include <deque>
#include <string>

class ChatClient {
public:
    ChatClient(asio::io_context& io_context,
               const asio::ip::tcp::resolver::results_type& endpoints);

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
};

