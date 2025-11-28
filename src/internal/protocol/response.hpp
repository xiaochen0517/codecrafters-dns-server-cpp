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

    static Response create(Request &req, std::vector<Answer> &ans);

    static Response parse(char *buffer, int size);

    std::vector<uint8_t> serialize();

  private:
    Request request;
    std::vector<Answer> answers;
};

#endif // DNS_RESPONSE_HPP
