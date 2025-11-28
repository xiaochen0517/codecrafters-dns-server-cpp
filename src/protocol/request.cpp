#include "internal/protocol/request.hpp"

Request Request::create(const Header &header, const std::vector<Question> &questions, const int endIndex)
{
    Request req;
    req.header = header;
    req.questions = questions;
    req.endIndex = endIndex;
    return req;
}
