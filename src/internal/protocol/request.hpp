#ifndef DNS_REQUEST_HPP
#define DNS_REQUEST_HPP

#include <cstdint>
#include <vector>

#include "internal/protocol/header.hpp"
#include "internal/protocol/question.hpp"

class Request
{
  public:
    Request()
    {
    }
    ~Request()
    {
    }

    static Request create(const Header &header, const std::vector<Question> &questions);

    Header getHeader()
    {
        return header;
    }
    std::vector<Question> getQuestions()
    {
        return questions;
    }

  private:
    Header header;
    std::vector<Question> questions;
};

#endif // DNS_REQUEST_HPP