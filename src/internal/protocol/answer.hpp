#ifndef DNS_ANSWER_HPP
#define DNS_ANSWER_HPP

#include <cstdint>
#include <string>
#include <vector>

#include "internal/protocol/class_type.hpp"
#include "internal/protocol/record_type.hpp"

struct Answer
{
    std::vector<std::string> labels; // Domain name represented as labels
    RecordType recordType;           // Type of the record
    ClassType classType;             // Class of the record
    uint32_t ttl;                    // Time to live
    std::string rdata;               // Resource data
};

class AnswerHelper
{
  public:
    static std::vector<uint8_t> serializeToNetwork(const Answer &answer);
};

#endif // DNS_ANSWER_HPP