#include "internal/protocol/request.hpp"

Request Request::create(const Header &header, const std::vector<Question> &questions)
{
    Request req;
    req.header = header;
    req.questions = questions;
    return req;
}