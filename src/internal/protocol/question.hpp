#ifndef DNS_QUESTION_HPP
#define DNS_QUESTION_HPP

#include <cstdint>
#include <string>
#include <vector>

#include "internal/protocol/class_type.hpp"
#include "internal/protocol/record_type.hpp"

class DNSQuestion
{
  public:
    DNSQuestion() {};
    ~DNSQuestion() {};

    static DNSQuestion deserialize(char *data, int &pos);

    std::vector<uint8_t> serialize() const;

    std::vector<std::string> getLabels() const
    {
        return labels;
    }

  private:
    std::vector<std::string> labels; // Encoded domain name labels
    RecordType recordType;           // Type of the query
    ClassType classType;             // Class of the query
};

#endif // DNS_QUESTION_HPP
