#pragma once
#include <string>
#include <nlohmann/json.hpp>

struct Message {
    std::string type;
    std::string from;
    std::string text;

    std::string to_json() const {
        nlohmann::json j;
        j["type"] = type;
        if (!from.empty()) j["from"] = from;
        if (!text.empty()) j["text"] = text;
        return j.dump() + "\n"; // framed with newline
    }

    static Message from_json(const std::string& s) {
        auto j = nlohmann::json::parse(s);
        Message msg;
        msg.type = j.value("type", "");
        msg.from = j.value("from", "");
        msg.text = j.value("text", "");
        return msg;
    }
};

