#ifndef DNS_CLASS_TYPE_HPP
#define DNS_CLASS_TYPE_HPP

#include <cstdint>
#include <netinet/in.h>

enum class ClassType : uint16_t
{
    IN = 1, // the Internet
    CS = 2, // the CSNET class (Obsolete - used only for examples in some obsolete RFCs)
    CH = 3, // the CHAOS class
    HS = 4, // Hesiod [Dyer 87]
};

class ClassTypeHelper
{
  public:
    static ClassType fromNetworkOrder(uint16_t netOrderValue)
    {
        return static_cast<ClassType>(ntohs(netOrderValue));
    }
    static uint16_t toNetworkOrder(ClassType classType)
    {
        return htons(static_cast<uint16_t>(classType));
    }
};

#endif // DNS_CLASS_TYPE_HPP