#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <vector>

#include "internal/protocol/answer.hpp"
#include "internal/protocol/header.hpp"
#include "internal/protocol/label.hpp"
#include "internal/protocol/parser.hpp"
#include "internal/protocol/question.hpp"
#include "internal/protocol/request.hpp"
#include "internal/protocol/response.hpp"

Response Response::create(Request &req, std::vector<Answer> &ans)
{
    return Response(req, ans);
}

Response Response::parse(char *buffer, int size)
{
    Request request = DNSParser::parseRequest(buffer, size);
    std::vector<Answer> answers;
    int startPos = request.getEndIndex();
    for (int index = 0; index < request.getHeader().ancount; index++)
    {
        std::vector<std::string> labels = LabelParser::parse(buffer, startPos);
        std::cout << "-------- Label Info --------" << std::endl;
        for (const auto &label : labels)
        {
            std::cout << "Label: " << label << std::endl;
        }
        std::cout << "-------- Label Info --------" << std::endl;
        // parse answer type and class
        uint16_t atype_net =
            (static_cast<uint16_t>(buffer[startPos])) | static_cast<uint16_t>(buffer[startPos + 1] << 8);
        RecordType atype = RecordTypeHelper::fromNetworkOrder(atype_net);
        startPos += 2;
        uint16_t aclass_net =
            (static_cast<uint16_t>(buffer[startPos])) | static_cast<uint16_t>(buffer[startPos + 1] << 8);
        ClassType aclass = ClassTypeHelper::fromNetworkOrder(aclass_net);
        startPos += 2;
        std::cout << "Answer Type: " << static_cast<uint16_t>(atype) << std::endl;
        std::cout << "Answer Class: " << static_cast<uint16_t>(aclass) << std::endl;
        // ttl
        uint32_t ttl_net;
        std::memcpy(&ttl_net, &buffer[startPos], sizeof(uint32_t));
        uint32_t ttl = ntohl(ttl_net);
        startPos += 4;
        std::cout << "Answer TTL: " << ttl << std::endl;
        // rdata
        uint8_t rdataLen = static_cast<uint8_t>(buffer[startPos]);
        std::string rdata(reinterpret_cast<char *>(&buffer[startPos + 1]), rdataLen);
        std::cout << "Answer RDATA: " << rdata << std::endl;
        // Init Answer
        Answer answer;
        answer.labels = labels;
        answer.recordType = atype;
        answer.classType = aclass;
        answer.ttl = ttl;
        answer.rdata = rdata;
        answers.push_back(answer);
    }
    return Response(request, answers);
}

void initHeader(Header &header, size_t questionSize)
{
    // Question 部分
    header.qr = 1;
    // 设置响应数量
    header.ancount = questionSize;
    if (header.opcode != 0)
    {
        header.rcode = 4; // Not Implemented
    }
}

void printQuestions(std::vector<Question> &questions)
{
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
}

void printAnswers(std::vector<Answer> &answers)
{
    // Answer 部分，需要根据 Questions 的数量来格式化数据
    for (const auto &answer : answers)
    {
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
    }
}

std::vector<uint8_t> Response::serialize()
{
    std::vector<uint8_t> responseData;
    // 将请求信息中的ID修改为1234（示例)
    Header header = request.getHeader();
    // Question 部分
    std::vector<Question> questions = request.getQuestions();
    initHeader(header, questions.size());
    printf(">>>>>>>> DNS Response Start >>>>>>>>\n");

    // 构建响应头
    std::array<uint8_t, 12> headerArray = HeaderHelper::serializeToNetwork(header);
    responseData.insert(responseData.end(), headerArray.begin(), headerArray.end());

    printQuestions(questions);
    // Question 部分，直接使用请求中的信息进行格式化即可
    for (const auto &question : questions)
    {
        std::vector<uint8_t> questionData = QuestionHelper::serializeToNetwork(question);
        responseData.insert(responseData.end(), questionData.begin(), questionData.end());
    }

    printAnswers(answers);
    // Answer 部分，遍历数组逐个写入
    for (const auto &answer : answers)
    {
        std::vector<uint8_t> answerData = AnswerHelper::serializeToNetwork(answer);
        responseData.insert(responseData.end(), answerData.begin(), answerData.end());
    }
    printf(">>>>>>>> DNS Response End  >>>>>>>>\n");
    return responseData;
}
