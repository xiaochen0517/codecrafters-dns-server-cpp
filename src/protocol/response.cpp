#include "internal/protocol/response.hpp"

std::vector<uint8_t> Response::serialize()
{
    std::vector<uint8_t> responseData;
    // 将请求信息中的ID修改为1234（示例)
    Header header = request.getHeader();
    header.qr = 1; // 设置为响应
    header.ancount = 1;
    if (header.opcode != 0)
    {
        header.rcode = 4; // Not Implemented
    }
    printf(">>>>>>>> DNS Response Start >>>>>>>>\n");
    // 构建响应头
    std::array<uint8_t, 12> headerArray = HeaderHelper::serializeToNetwork(header);
    responseData.insert(responseData.end(), headerArray.begin(), headerArray.end());
    // Question 部分
    std::vector<Question> questions = request.getQuestions();
    for (const auto &question : questions)
    {
        printf("Question Labels: ");
        for (const auto &label : question.labels)
        {
            printf("%s.", label.c_str());
        }
        printf("\n");
        printf("Question Type: %u\n", static_cast<uint16_t>(question.qtype));
        printf("Question Class: %u\n", static_cast<uint16_t>(question.qclass));
    }
    for (const auto &question : questions)
    {
        std::vector<uint8_t> questionData = QuestionHelper::serializeToNetwork(question);
        responseData.insert(responseData.end(), questionData.begin(), questionData.end());
    }
    // Answer 部分
    printf("Answer Labels: ");
    for (const auto &label : answer.labels)
    {
        printf("%s.", label.c_str());
    }
    printf("\n");
    printf("Answer Type: %u\n", static_cast<uint16_t>(answer.recordType));
    printf("Answer Class: %u\n", static_cast<uint16_t>(answer.classType));
    printf("Answer TTL: %u\n", answer.ttl);
    printf("Answer RDATA: ");
    for (unsigned char c : answer.rdata)
    {
        printf("%u.", static_cast<uint8_t>(c));
    }
    printf("\n");
    std::vector<uint8_t> answerData = AnswerHelper::serializeToNetwork(answer);
    responseData.insert(responseData.end(), answerData.begin(), answerData.end());
    printf(">>>>>>>> DNS Response End  >>>>>>>>\n");
    return responseData;
}