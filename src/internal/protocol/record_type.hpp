#ifndef DNS_RECORD_TYPE_HPP
#define DNS_RECORD_TYPE_HPP

#include <cstdint>
#include <netinet/in.h>

enum class RecordType : uint16_t
{
    A = 1,        // a host address
    NS = 2,       // an authoritative name server
    MD = 3,       // a mail destination (Obsolete - use MX)
    MF = 4,       // a mail forwarder (Obsolete - use MX)
    CNAME = 5,    // the canonical name for an alias
    SOA = 6,      // marks the start of a zone of authority
    MB = 7,       // a mailbox domain name (EXPERIMENTAL)
    MG = 8,       // a mail group member (EXPERIMENTAL)
    MR = 9,       // a mail rename domain name (EXPERIMENTAL)
    RR_NULL = 10, // a null RR (EXPERIMENTAL)
    WKS = 11,     // a well known service description
    PTR = 12,     // a domain name pointer
    HINFO = 13,   // host information
    MINFO = 14,   // mailbox or mail list information
    MX = 15,      // mail exchange
    TXT = 16,     // text strings
};

class RecordTypeHelper
{
  public:
    static RecordType fromNetworkOrder(uint16_t netOrderValue)
    {
        return static_cast<RecordType>(ntohs(netOrderValue));
    }
    static uint16_t toNetworkOrder(RecordType recordType)
    {
        return htons(static_cast<uint16_t>(recordType));
    }
};

#endif // DNS_RECORD_TYPE_HPP