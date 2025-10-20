#include "chat_client.hpp"
#include <asio.hpp>
#include <iostream>
#include <thread>

using asio::ip::tcp;

ChatClient::ChatClient(asio::io_context& io_context,
                       const tcp::resolver::results_type& endpoints,
                       std::string username)
    : io_context_(io_context), socket_(io_context), username_(std::move(username)) {
    connect(endpoints);
}

void ChatClient::write(const std::string& msg) {
    asio::post(io_context_, [this, msg]() {
        bool writing = !write_msgs_.empty();
        write_msgs_.push_back(msg + "\n");
        if (!writing)
            do_write();
    });
}

void ChatClient::close() {
    asio::post(io_context_, [this]() { socket_.close(); });
}

void ChatClient::connect(const tcp::resolver::results_type& endpoints) {
    asio::async_connect(socket_, endpoints,
        [this](std::error_code ec, tcp::endpoint) {
            if (!ec) {
                Message join_msg{"join", username_, ""};
                write(join_msg.to_json());
                do_read();
            }
            else
                std::cerr << "Connect failed: " << ec.message() << "\n";
        });
}

void ChatClient::do_read() {
    asio::async_read_until(socket_, asio::dynamic_buffer(read_buffer_), '\n',
        [this](std::error_code ec, std::size_t length) {
            if (!ec) {
                std::cout << ">> " << read_buffer_.substr(0, length);
                read_buffer_.erase(0, length);
                do_read();
            } else {
                std::cout << "Disconnected: " << ec.message() << "\n";
                socket_.close();
            }
        });
}

void ChatClient::do_write() {
    asio::async_write(socket_,
        asio::buffer(write_msgs_.front()),
        [this](std::error_code ec, std::size_t) {
            if (!ec) {
                write_msgs_.pop_front();
                if (!write_msgs_.empty())
                    do_write();
            } else {
                std::cerr << "Write failed: " << ec.message() << "\n";
                socket_.close();
            }
        });
}
