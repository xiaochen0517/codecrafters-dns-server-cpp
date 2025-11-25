#ifndef DNS_RESPONSE_HPP
#define DNS_RESPONSE_HPP

#include <cstdint>
#include <vector>

#include "internal/protocol/request.hpp"

class Response
{
public:
  Response(Request &req) : request(req) {}
  ~Response() {}

  std::vector<uint8_t> serialize();

private:
  Request request;
};

#endif // DNS_RESPONSE_HPP