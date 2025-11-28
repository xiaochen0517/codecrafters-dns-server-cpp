#ifndef DNS_PARSER_HPP
#define DNS_PARSER_HPP

#include "internal/protocol/class_type.hpp"
#include "internal/protocol/record_type.hpp"

class DNSParser
{
  public:
    static RecordType parseRecordType(const char *data, int &pos);

    static ClassType parseClassType(const char *data, int &pos);
};

#endif // DNS_PARSER_HPP
