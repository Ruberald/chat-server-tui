#pragma once
#include <asio.hpp>
#include <memory>
#include <set>
#include <string>

class ChatSession;
class ChatServer {
public:
    ChatServer(asio::io_context& io_context, unsigned short port);

    void start_accept();

    void join(std::shared_ptr<ChatSession> session);
    void leave(std::shared_ptr<ChatSession> session);
    void deliver(const std::string& message);

private:
    asio::ip::tcp::acceptor acceptor_;
    std::set<std::shared_ptr<ChatSession>> sessions_;
    void accept_connection();
};

