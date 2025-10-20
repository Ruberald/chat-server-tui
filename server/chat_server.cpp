#include "chat_server.hpp"
#include <iostream>
#include <deque>
#include <asio.hpp>

#include <chat_message.hpp>

using asio::ip::tcp;

class ChatSession : public std::enable_shared_from_this<ChatSession> {
public:
    ChatSession(tcp::socket socket, ChatServer& server)
        : socket_(std::move(socket)), server_(server) {}

    void start() {
        server_.join(shared_from_this());
        read_message();
    }

    void deliver(const std::string& msg) {
        bool writing = !write_msgs_.empty();
        write_msgs_.push_back(msg);
        if (!writing)
            write_message();
    }

    std::string username_;

private:
    void read_message() {
        auto self(shared_from_this());
        asio::async_read_until(socket_, asio::dynamic_buffer(read_buffer_), '\n',
            [this, self](std::error_code ec, std::size_t length) {
                if (!ec) {
                    std::string msg_text(read_buffer_.substr(0, length));
                    read_buffer_.erase(0, length);

                    try {
                        Message msg = Message::from_json(msg_text);

                        if (msg.type == "join") {
                            username_ = msg.from;
                            server_.deliver("* " + username_ + " joined the chat\n");
                        } else if (msg.type == "message") {
                            std::string formatted = "[" + msg.from + "]: " + msg.text + "\n";
                            server_.deliver(formatted);
                        }
                    } catch (...) {
                        std::cerr << "Invalid message format\n";
                    }
                    read_message();
                } else {
                    server_.leave(shared_from_this());
                }
            });
    }

    void write_message() {
        auto self(shared_from_this());
        asio::async_write(socket_,
            asio::buffer(write_msgs_.front()),
            [this, self](std::error_code ec, std::size_t) {
                if (!ec) {
                    write_msgs_.pop_front();
                    if (!write_msgs_.empty())
                        write_message();
                } else {
                    server_.leave(shared_from_this());
                }
            });
    }

    tcp::socket socket_;
    ChatServer& server_;
    std::string read_buffer_;
    std::deque<std::string> write_msgs_;
};

ChatServer::ChatServer(asio::io_context& io_context, unsigned short port)
    : acceptor_(io_context, tcp::endpoint(tcp::v4(), port)) {}

void ChatServer::start_accept() {
    accept_connection();
}

void ChatServer::accept_connection() {
    acceptor_.async_accept([this](std::error_code ec, tcp::socket socket) {
        if (!ec)
            std::make_shared<ChatSession>(std::move(socket), *this)->start();
        accept_connection();
    });
}

void ChatServer::join(std::shared_ptr<ChatSession> session) {
    sessions_.insert(session);
    std::cout << "Client joined. Active: " << sessions_.size() << "\n";
}

void ChatServer::leave(std::shared_ptr<ChatSession> session) {
    if (!session->username_.empty())
        deliver("* " + session->username_ + " left the chat\n");
    sessions_.erase(session);
    std::cout << "Client left. Active: " << sessions_.size() << "\n";
}

void ChatServer::deliver(const std::string& message) {
    for (auto& session : sessions_)
        session->deliver(message);
}

