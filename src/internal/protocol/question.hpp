#ifndef DNS_QUESTION_HPP
#define DNS_QUESTION_HPP

#include <cstdint>
#include <vector>
#include <string>

#include "internal/protocol/record_type.hpp"
#include "internal/protocol/class_type.hpp"

struct Question
{
    std::vector<std::string> labels; // Encoded domain name labels
    RecordType qtype;      // Type of the query
    ClassType qclass;     // Class of the query
};

namespace QuestionHelper
{
    // Serialize Question to network byte order
    static std::vector<uint8_t> serializeToNetwork(const Question &question)
    {
        std::vector<uint8_t> buffer;

        // Encode labels
        for (const auto &label : question.labels)
        {
            buffer.push_back(static_cast<uint8_t>(label.size()));
            buffer.insert(buffer.end(), label.begin(), label.end());
        }
        buffer.push_back(0); // End of labels

        // Append QTYPE
        uint16_t qtype_net = static_cast<uint16_t>(question.qtype);
        buffer.push_back(static_cast<uint8_t>((qtype_net >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>(qtype_net & 0xFF));

        // Append QCLASS
        uint16_t qclass_net = static_cast<uint16_t>(question.qclass);
        buffer.push_back(static_cast<uint8_t>((qclass_net >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>(qclass_net & 0xFF));

        return buffer;
    }
}

#endif // DNS_QUESTION_HPP