#include <cstdint>

#include "internal/protocol/parser.hpp"

RecordType DNSParser::parseRecordType(const char *data, int &pos)
{
    uint16_t recordTypeNet = (static_cast<uint16_t>(data[pos])) | static_cast<uint16_t>(data[pos + 1] << 8);
    RecordType recordType = RecordTypeHelper::fromNetworkOrder(recordTypeNet);
    pos += 2;
    return recordType;
}

ClassType DNSParser::parseClassType(const char *data, int &pos)
{

    uint16_t classTypeNet = (static_cast<uint16_t>(data[pos])) | static_cast<uint16_t>(data[pos + 1] << 8);
    ClassType classType = ClassTypeHelper::fromNetworkOrder(classTypeNet);
    pos += 2;
    return classType;
}
