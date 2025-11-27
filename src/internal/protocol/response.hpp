#ifndef DNS_RESPONSE_HPP
#define DNS_RESPONSE_HPP

#include <cstdint>
#include <vector>

#include "internal/protocol/answer.hpp"
#include "internal/protocol/request.hpp"

class Response
{
  public:
    Response(Request &req, std::vector<Answer> &ans) : request(req), answers(ans)
    {
    }
    ~Response()
    {
    }

    std::vector<uint8_t> serialize();

  private:
    Request request;
    std::vector<Answer> answers;
};

#endif // DNS_RESPONSE_HPP
