#include <iostream>

#include "internal/protocol/label.hpp"
#include "internal/protocol/parser.hpp"
#include "internal/protocol/question.hpp"

DNSQuestion DNSQuestion::deserialize(char *data, int &pos)
{
    // 1. 解析 labels
    std::vector<std::string> labels = LabelParser::parse(data, pos);
    std::cout << "-------- Label Info --------" << std::endl;
    for (const auto &label : labels)
    {
        std::cout << "Label: " << label << std::endl;
    }
    std::cout << "-------- Label Info --------" << std::endl;

    // 2. 解析 type
    RecordType recordType = DNSParser::parseRecordType(data, pos);
    std::cout << "[D] Question Type: " << static_cast<uint16_t>(recordType) << std::endl;
    // 3. 解析 class
    ClassType classType = DNSParser::parseClassType(data, pos);
    std::cout << "[D] Question Class: " << static_cast<uint16_t>(classType) << std::endl;
    // 4. 构造文件块
    DNSQuestion question;
    question.labels = labels;
    question.recordType = recordType;
    question.classType = classType;
    return question;
}

std::vector<uint8_t> DNSQuestion::serialize() const
{
    std::vector<uint8_t> buffer;

    // Encode labels
    for (const auto &label : this->labels)
    {
        buffer.push_back(static_cast<uint8_t>(label.size()));
        buffer.insert(buffer.end(), label.begin(), label.end());
    }
    buffer.push_back(0); // End of labels

    // Append QTYPE
    uint16_t qtype_net = static_cast<uint16_t>(this->recordType);
    buffer.push_back(static_cast<uint8_t>((qtype_net >> 8) & 0xFF));
    buffer.push_back(static_cast<uint8_t>(qtype_net & 0xFF));

    // Append QCLASS
    uint16_t qclass_net = static_cast<uint16_t>(this->classType);
    buffer.push_back(static_cast<uint8_t>((qclass_net >> 8) & 0xFF));
    buffer.push_back(static_cast<uint8_t>(qclass_net & 0xFF));

    std::cout << "-------- Label Info --------" << std::endl;
    for (const auto &label : this->labels)
    {
        std::cout << "Label: " << label << std::endl;
    }
    std::cout << "-------- Label Info --------" << std::endl;
    std::cout << "[S] Question Type: " << static_cast<uint16_t>(this->recordType) << std::endl;
    std::cout << "[S] Question Class: " << static_cast<uint16_t>(this->classType) << std::endl;

    return buffer;
}
