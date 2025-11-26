#include "internal/protocol/response.hpp"

std::vector<uint8_t> Response::serialize()
{
  std::vector<uint8_t> responseData;
  // 将请求信息中的ID修改为1234（示例)
  Header header = request.getHeader();
  header.qr = 1; // 设置为响应
  header.id = 1234;
  header.ancount = 1;
  // 构建响应头
  std::array<uint8_t, 12> headerArray = HeaderHelper::serializeToNetwork(header);
  responseData.insert(responseData.end(), headerArray.begin(), headerArray.end());
  // Question 部分
  std::vector<Question> questions = request.getQuestions();
  for (const auto &question : questions)
  {
    std::vector<uint8_t> questionData = QuestionHelper::serializeToNetwork(question);
    responseData.insert(responseData.end(), questionData.begin(), questionData.end());
  }
  // Answer 部分
  std::vector<uint8_t> answerData = AnswerHelper::serializeToNetwork(answer);
  responseData.insert(responseData.end(), answerData.begin(), answerData.end());
  return responseData;
}