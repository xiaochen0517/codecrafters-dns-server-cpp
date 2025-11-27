#ifndef DNS_RESPONSE_HPP
#define DNS_RESPONSE_HPP

#include <cstdint>
#include <vector>

#include "internal/protocol/answer.hpp"
#include "internal/protocol/request.hpp"

class Response
{
  public:
    Response(Request &req, Answer &ans) : request(req), answer(ans)
    {
    }
    ~Response()
    {
    }

    std::vector<uint8_t> serialize();

  private:
    Request request;
    Answer answer;
};

#endif // DNS_RESPONSE_HPP