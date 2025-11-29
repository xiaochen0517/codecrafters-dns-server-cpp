#include <cstring>
#include <iostream>
#include <netinet/in.h>

#include "internal/protocol/answer.hpp"
#include "internal/protocol/class_type.hpp"
#include "internal/protocol/label.hpp"
#include "internal/protocol/parser.hpp"
#include "internal/protocol/record_type.hpp"

DNSAnswer DNSAnswer::createDefaultAnswer(const DNSQuestion &question)
{
    DNSAnswer answer;
    answer.labels = question.getLabels();
    answer.recordType = RecordType::A;
    answer.classType = ClassType::IN;
    answer.ttl = 300;
    answer.rdata = std::string("\x08\x08\x08\x08", 4); // 8.8.8.8
    return answer;
}

DNSAnswer DNSAnswer::deserialize(char *data, int &pos)
{
    std::vector<std::string> labels = LabelParser::parse(data, pos);
    std::cout << "-------- Label Info --------" << std::endl;
    for (const auto &label : labels)
    {
        std::cout << "Label: " << label << std::endl;
    }
    std::cout << "-------- Label Info --------" << std::endl;
    // parse answer type and class
    RecordType recordType = DNSParser::parseRecordType(data, pos);
    ClassType classType = DNSParser::parseClassType(data, pos);
    std::cout << "[D] Answer Type: " << static_cast<uint16_t>(recordType) << std::endl;
    std::cout << "[D] Answer Class: " << static_cast<uint16_t>(classType) << std::endl;
    // ttl
    uint32_t ttl_net;
    std::memcpy(&ttl_net, &data[pos], sizeof(uint32_t));
    uint32_t ttl = ntohl(ttl_net);
    pos += 4;
    std::cout << "[D] Answer TTL: " << ttl << std::endl;
    // rdata
    uint16_t rdataLenNet = (static_cast<uint16_t>(data[pos])) | static_cast<uint16_t>(data[pos + 1] << 8);
    uint16_t rdataLen = ntohs(rdataLenNet);
    std::cout << "[D] Answer RDATA Length: " << rdataLen << std::endl;
    std::string rdata(reinterpret_cast<char *>(&data[pos + 2]), rdataLen);
    std::cout << "[D] Answer RDATA: ";
    for (unsigned char c : rdata)
    {
        printf("%02x:%d ", c, c);
    }
    std::cout << std::endl;

    DNSAnswer answer;
    answer.labels = labels;
    answer.recordType = recordType;
    answer.classType = classType;
    answer.ttl = ttl;
    answer.rdata = rdata;
    return answer;
}

std::vector<uint8_t> DNSAnswer::serialize() const
{
    std::vector<uint8_t> buffer;

    // Serialize labels
    for (const auto &label : this->labels)
    {
        buffer.push_back(static_cast<uint8_t>(label.size()));
        buffer.insert(buffer.end(), label.begin(), label.end());
    }
    buffer.push_back(0); // End of labels

    // Serialize record type
    uint16_t typeNet = htons(static_cast<uint16_t>(this->recordType));
    buffer.push_back(reinterpret_cast<uint8_t *>(&typeNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&typeNet)[1]);

    // Serialize class type
    uint16_t classNet = ClassTypeHelper::toNetworkOrder(this->classType);
    buffer.push_back(reinterpret_cast<uint8_t *>(&classNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&classNet)[1]);

    // Serialize TTL
    uint32_t ttlNet = htonl(this->ttl);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[1]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[2]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[3]);

    // Serialize RDATA length and RDATA
    uint16_t rdataLen = static_cast<uint16_t>(this->rdata.size());
    uint16_t rdataLenNet = htons(rdataLen);
    buffer.push_back(reinterpret_cast<uint8_t *>(&rdataLenNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&rdataLenNet)[1]);

    buffer.insert(buffer.end(), this->rdata.begin(), this->rdata.end());

    std::cout << "-------- Label Info --------" << std::endl;
    for (const auto &label : this->labels)
    {
        std::cout << "Label: " << label << std::endl;
    }
    std::cout << "-------- Label Info --------" << std::endl;
    std::cout << "[S] Answer Type: " << static_cast<uint16_t>(this->recordType) << std::endl;
    std::cout << "[S] Answer Class: " << static_cast<uint16_t>(this->classType) << std::endl;
    std::cout << "[S] Answer RDATA Size: " << rdataLen << std::endl;
    std::cout << "[S] Answer RDATA: ";
    for (unsigned char c : this->rdata)
    {
        printf("%02x:%d ", c, c);
    }
    std::cout << std::endl;

    return buffer;
}
