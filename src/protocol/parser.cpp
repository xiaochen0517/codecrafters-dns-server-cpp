#include <iostream>
#include <string>

#include "internal/protocol/parser.hpp"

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

    std::vector<std::string> labels;
    size_t pos = 12;
    while (true)
    {
        uint8_t len = static_cast<uint8_t>(data[pos]);
        if (len == 0)
        {
            pos += 1;
            break;
        }
        std::string label(reinterpret_cast<char *>(&data[pos + 1]), len);
        labels.push_back(label);
        pos += len + 1;
    }

    for (const auto &label : labels)
    {
        std::cout << "Label: " << label << std::endl;
    }

    // parse question type and class
    uint16_t qtype_net = (static_cast<uint16_t>(data[pos])) | static_cast<uint16_t>(data[pos + 1] << 8);
    RecordType qtype = RecordTypeHelper::fromNetworkOrder(qtype_net);
    pos += 2;
    uint16_t qclass_net = (static_cast<uint16_t>(data[pos])) | static_cast<uint16_t>(data[pos + 1] << 8);
    ClassType qclass = ClassTypeHelper::fromNetworkOrder(qclass_net);
    pos += 2;
    std::cout << "Question Type: " << static_cast<uint16_t>(qtype) << std::endl;
    std::cout << "Question Class: " << static_cast<uint16_t>(qclass) << std::endl;

    // construct Question
    Question question;
    question.labels = labels;
    question.qtype = qtype;
    question.qclass = qclass;

    printf("<<<<<<<< DNS Request End  <<<<<<<<\n");

    return Request::create(recvheader, {question});
}