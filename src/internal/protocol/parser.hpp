#ifndef DNS_PARSER_HPP
#define DNS_PARSER_HPP

#include <string>

#include "internal/protocol/request.hpp"

namespace DNSParser
{
    Request parseRequest(char *data, size_t length);
}

#endif // DNS_PARSER_HPP