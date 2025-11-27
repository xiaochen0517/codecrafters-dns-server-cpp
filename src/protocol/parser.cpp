#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "internal/protocol/parser.hpp"

std::vector<std::string> parseLabels(char *data, size_t &startPos)
{
    std::vector<std::string> labels;
    while (true)
    {
        uint8_t len = static_cast<uint8_t>(data[startPos]);
        // 检查是否已经解析完成处于末尾
        if (len == 0)
        {
            startPos += 1;
            break;
        }
        // 检查前两个bit是否为1
        else if ((len & 0xC0) == 0xC0)
        {
            // 发现指针压缩，需要解析指定数据
            // 由于指针由前一个的后 6 位与下一个8位合并组成，获取下一个 8 位内容并进行合并
            startPos += 1;
            uint8_t halfPointer = static_cast<uint8_t>(data[startPos]);
            uint16_t pointer = ((len & 0x3F) << 8) | halfPointer;
            size_t compStartPos = static_cast<size_t>(pointer);
            // 递归解析
            std::vector<std::string> compLabels = parseLabels(data, compStartPos);
            labels.insert(labels.end(), compLabels.begin(), compLabels.end());
            startPos += 1;
            break;
        }
        // 如果既不是末尾也不是指针，则截取对应长度的字符串加入到 labels
        else
        {
            std::string label(reinterpret_cast<char *>(&data[startPos + 1]), len);
            labels.push_back(label);
            startPos += len + 1;
        }
    }
    return labels;
}

Request DNSParser::parseRequest(char *data, size_t length)
{

    printf("<<<<<<<< DNS Request Start <<<<<<<<\n");
    printf("Received %ld bytes\n", length);

    // read header uint8_t array from buffer
    std::array<uint8_t, 12> headerBytes;
    std::memcpy(headerBytes.data(), data, 12);

    Header recvheader = HeaderHelper::serializeFromNetwork(headerBytes);

    printf("Header ID: %u\n", recvheader.id);
    printf("QR: %u\n", recvheader.qr);
    printf("Question Count: %u\n", recvheader.qdcount);

    // start with 12 bytes response, read request label <len><label>
    std::vector<Question> questions;
    size_t startPos = 12;
    for (int qIndex = 0; qIndex < recvheader.qdcount; qIndex++)
    {
        printf("Parse labels start position: %ld\n", startPos);
        std::vector<std::string> labels = parseLabels(data, startPos);
        for (const auto &label : labels)
        {
            std::cout << "Label: " << label << std::endl;
        }
        // parse question type and class
        uint16_t qtype_net = (static_cast<uint16_t>(data[startPos])) | static_cast<uint16_t>(data[startPos + 1] << 8);
        RecordType qtype = RecordTypeHelper::fromNetworkOrder(qtype_net);
        startPos += 2;
        uint16_t qclass_net = (static_cast<uint16_t>(data[startPos])) | static_cast<uint16_t>(data[startPos + 1] << 8);
        ClassType qclass = ClassTypeHelper::fromNetworkOrder(qclass_net);
        startPos += 2;
        std::cout << "Question Type: " << static_cast<uint16_t>(qtype) << std::endl;
        std::cout << "Question Class: " << static_cast<uint16_t>(qclass) << std::endl;
        // construct Question
        Question question;
        question.labels = labels;
        question.qtype = qtype;
        question.qclass = qclass;
        questions.push_back(question);
    }

    printf("<<<<<<<< DNS Request End  <<<<<<<<\n");

    return Request::create(recvheader, questions);
}
