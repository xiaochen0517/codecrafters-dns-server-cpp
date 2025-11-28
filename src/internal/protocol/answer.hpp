#ifndef DNS_ANSWER_HPP
#define DNS_ANSWER_HPP

#include <cstdint>
#include <string>
#include <vector>

#include "internal/protocol/class_type.hpp"
#include "internal/protocol/question.hpp"
#include "internal/protocol/record_type.hpp"

class DNSAnswer
{
  public:
    static DNSAnswer createDefaultAnswer(const DNSQuestion &question);

    static DNSAnswer deserialize(char *data, int &pos);

    std::vector<uint8_t> serialize() const;

  private:
    std::vector<std::string> labels; // Domain name represented as labels
    RecordType recordType;           // Type of the record
    ClassType classType;             // Class of the record
    uint32_t ttl;                    // Time to live
    std::string rdata;               // Resource data
};

#endif // DNS_ANSWER_HPP
