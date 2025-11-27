#include "internal/protocol/response.hpp"

std::vector<uint8_t> Response::serialize()
{
    std::vector<uint8_t> responseData;
    // 将请求信息中的ID修改为1234（示例)
    Header header = request.getHeader();
    // Question 部分
    std::vector<Question> questions = request.getQuestions();
    header.qr = 1;
    // 设置响应数量
    header.ancount = questions.size();
    if (header.opcode != 0)
    {
        header.rcode = 4; // Not Implemented
    }
    printf(">>>>>>>> DNS Response Start >>>>>>>>\n");
    // 构建响应头
    std::array<uint8_t, 12> headerArray = HeaderHelper::serializeToNetwork(header);
    responseData.insert(responseData.end(), headerArray.begin(), headerArray.end());
    // 打印一下返回的信息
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
    // Question 部分，直接使用请求中的信息进行格式化即可

    for (const auto &question : questions)
    {
        std::vector<uint8_t> questionData = QuestionHelper::serializeToNetwork(question);
        responseData.insert(responseData.end(), questionData.begin(), questionData.end());
    }
    // Answer 部分，需要根据 Questions 的数量来格式化数据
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
    for (const auto &question : questions)
    {
        std::vector<uint8_t> answerData = AnswerHelper::serializeToNetwork(answer);
        responseData.insert(responseData.end(), answerData.begin(), answerData.end());
    }
    printf(">>>>>>>> DNS Response End  >>>>>>>>\n");
    return responseData;
}
