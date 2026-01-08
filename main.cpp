#include "moex_asts_fast_message_templates.h"
#include <fstream>
#include <iostream>
#include <string>
#include <variant>

struct TestHandler {
    template <typename T>
    void operator()(const T&) { std::cout << typeid(T).name() << std::endl; }
    void operator()(const Generated::X_OLR_FOND& t)
    {
        std::cout << "seq: " << t.MsgSeqNum() << ":\n";
        for (const auto& entry : t.GroupMDEntries()) {
            std::cout << "Price: " << (bool(entry.MDEntryPx()) ? entry.MDEntryPx()->mantissa : 0) << ", "
                      << "Size: " << (bool(entry.MDEntrySize()) ? entry.MDEntrySize()->mantissa : 0) << ", "
                      << "Id: " << (bool(entry.MDEntryID()) ? *entry.MDEntryID() : "unknown") << ", "
                      << "Type: " << (bool(entry.MDEntryType()) ? entry.MDEntryType()->c_str() : "") << ", "
                      << "Symbol: " << (bool(entry.Symbol()) ? entry.Symbol()->c_str() : "") << ", "
                      << "Board: " << (bool(entry.TradingSessionID()) ? entry.TradingSessionID()->c_str() : "") << ", "
                      << "Date: " << (bool(entry.MDEntryDate()) ? *entry.MDEntryDate() : 0) << ", "
                      << "Time: " << (bool(entry.MDEntryTime()) ? *entry.MDEntryTime() : 0) << "\n";
        }
    }
};

inline unsigned char hex_char_to_int(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    throw std::invalid_argument("Invalid hex character");
}

std::vector<std::vector<char>> load_buffers(const std::string& filename)
{
    std::vector<std::vector<char>> result;
    std::ifstream f(filename);

    if (!f.is_open() || f.bad())
        throw std::runtime_error("Can't open the given file: `" + filename + "`");

    std::string line;
    while (std::getline(f, line)) {
        if (line.empty())
            continue;
        if (line.size() % 2 != 0) {
            throw std::runtime_error("Odd length hex string");
        }
        std::vector<char> raw_bytes;
        for (size_t i = 0; i < line.size(); i += 2) {
            unsigned char high = hex_char_to_int(line[i]);
            unsigned char low = hex_char_to_int(line[i + 1]);
            unsigned char byte = (high << 4) | low;
            raw_bytes.push_back(static_cast<char>(byte));
        }
        result.push_back(std::move(raw_bytes));
    }

    return result;
}

int main()
{
    auto buffers = load_buffers("X_OLR_PAYLOADS.txt");
    using Decoder = Generated::AllTemplatesSchema;
    typename Decoder::Context ctx;
    TestHandler handler;
    for (const auto& buffer : buffers) {
        uint32_t cur_seq = *reinterpret_cast<const uint32_t*>(buffer.data());
        std::cout << cur_seq << std::endl;
        const char* ptr = buffer.data() + sizeof(uint32_t);
        const char* end_ptr = buffer.data() + buffer.size();

        auto [var, state] = Decoder::decode(ptr, end_ptr, ctx);
        if (!state.ok()) {
            std::cout << "Decoding Failed!" << std::endl;
            return 1;
        }
        std::visit(handler, var);
    }

    return 0;
}
