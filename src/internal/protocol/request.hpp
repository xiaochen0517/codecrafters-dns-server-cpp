#ifndef DNS_REQUEST_HPP
#define DNS_REQUEST_HPP

#include <cstdint>
#include <exception>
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

    static Request create(const Header &header, const std::vector<Question> &questions, const int endIndex);

    Header getHeader()
    {
        return header;
    }
    std::vector<Question> getQuestions()
    {
        return questions;
    }
    int getEndIndex()
    {
        return endIndex;
    }

  private:
    Header header;
    std::vector<Question> questions;
    int endIndex;
};

#endif // DNS_REQUEST_HPP
