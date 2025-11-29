#include <arpa/inet.h>
#include <array>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <optional>
#include <stdio.h>
#include <string>
#include <vector>

#include "internal/commands/command_parser.hpp"
#include "internal/protocol/answer.hpp"
#include "internal/protocol/dns_server.hpp"
#include "internal/protocol/header.hpp"
#include "internal/protocol/question.hpp"

DNSServer::DNSServer(int udpSocket) : udpSocket(udpSocket), clientAddrLen(sizeof(clientAddress))
{
}

DNSServer::~DNSServer()
{
    close(udpSocket);
}

bool requestProxyData(const char *destIP, int destPort, const char *sendData, const int sendDataSize, char *recvBuffer,
                      int bufferSize, int timeoutSec = 5)
{
    // 创建 UDP 套接字
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        perror("socket creation failed");
        return false;
    }

    // 设置接收超时时间
    struct timeval tv;
    tv.tv_sec = timeoutSec;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    // 设置目标地址结构
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(destPort);
    inet_pton(AF_INET, destIP, &servaddr.sin_addr);

    // 发送数据
    ssize_t sentBytes = sendto(sockfd, sendData, sendDataSize, 0, (const struct sockaddr *)&servaddr, sizeof(servaddr));

    if (sentBytes < 0)
    {
        perror("sendto failed");
        close(sockfd);
        return false;
    }
    std::cout << "sent " << sentBytes << " bytes" << std::endl;

    // 接收响应数据
    struct sockaddr_in clientaddr;
    socklen_t clientaddr_len = sizeof(clientaddr);

    ssize_t recvBytes =
        recvfrom(sockfd, recvBuffer, bufferSize - 1, 0, (struct sockaddr *)&clientaddr, &clientaddr_len);

    if (recvBytes < 0)
    {
        perror("recvfrom failed");
        close(sockfd);
        return false;
    }

    // 以 null 结尾
    recvBuffer[recvBytes] = '\0';
    std::cout << "received " << recvBytes << " bytes: " << recvBuffer << std::endl;

    close(sockfd);
    return true;
}

struct ProxyHost
{
    std::string ip;
    int port;
};

ProxyHost parseProxyHost(std::string &resolver)
{
    size_t endIndex = resolver.find(":");
    std::string ip = resolver.substr(0, endIndex);
    int port = std::stoi(resolver.substr(endIndex + 1, resolver.size()));
    return ProxyHost(ip, port);
}

std::vector<uint8_t> buildQueryData(const DNSHeader &header, const DNSQuestion &question)
{
    std::vector<uint8_t> data;
    DNSHeader proxyHeader = DNSHeader::createProxyHeader();
    std::array<uint8_t, 12> headerData = proxyHeader.serialize();
    data.insert(data.end(), headerData.begin(), headerData.end());
    std::vector<uint8_t> questionData = question.serialize();
    data.insert(data.end(), questionData.begin(), questionData.end());
    return data;
}

std::optional<DNSAnswer> getProxyAnswer(const ProxyHost &host, const DNSHeader &header, const DNSQuestion &question)
{
    // 1. 创建缓冲区
    int recvBufferSize = 512;
    char recvBuffer[recvBufferSize];
    // 2. 请求代理服务器
    std::cout << "\nProxy Build Query Data ----\n";
    std::vector<uint8_t> queryData = buildQueryData(header, question);
    requestProxyData(host.ip.c_str(), host.port, reinterpret_cast<char *>(queryData.data()), queryData.size(),
                     recvBuffer, recvBufferSize);
    // 3. 解析请求数据
    std::cout << "\nProxy Parse Response ----\n";
    int position = 12;
    DNSHeader proxyHeader = DNSHeader::deserialize(recvBuffer);
    DNSQuestion proxyQuestion = DNSQuestion::deserialize(recvBuffer, position);
    if (proxyHeader.getAnswerCount() != 1)
    {
        return std::nullopt;
    }
    DNSAnswer proxyAnswer = DNSAnswer::deserialize(recvBuffer, position);
    return proxyAnswer;
}

void DNSServer::resolve(CommandInfo &commandInfo)
{
    // 清空 buffer
    memset(buffer, 0, sizeof(buffer));

    // Receive data
    int bytesRead = recvfrom(udpSocket, buffer, sizeof(buffer), 0, reinterpret_cast<struct sockaddr *>(&clientAddress),
                             &clientAddrLen);
    if (bytesRead == -1)
    {
        perror("None receive data!");
        return;
    }
    std::cout << "\n ======== Request Start ======== \n";
    std::cout << "Received Data, Size: " << bytesRead << "\n";

    int position = 12;

    std::cout << "\nParser Header -------- \n";
    // 1. 解析请求头
    DNSHeader header = DNSHeader::deserialize(buffer);

    std::cout << "\nParser Question -------- \n";
    // 2. 检查请求头
    uint16_t questionCount = header.getQuestionCount();

    // 3. 解析请求问题
    std::vector<DNSQuestion> questions;
    for (int index = 0; index < questionCount; index++)
    {
        DNSQuestion question = DNSQuestion::deserialize(buffer, position);
        questions.push_back(question);
    }

    // 检查请求并使用不同的处理方式
    std::vector<DNSAnswer> answers;

    if (header.getOperationCode() != 0)
    {
        header.setResponseCode(4);
    }
    // 检查当前服务器是否开启了代理功能
    else if (!commandInfo.resolver.empty())
    {
        std::cout << "\nRequest Proxy Server -------- \n";
        ProxyHost host = parseProxyHost(commandInfo.resolver);
        for (const auto question : questions)
        {
            std::optional<DNSAnswer> proxyAnswer = getProxyAnswer(host, header, question);
            if (proxyAnswer.has_value())
            {
                answers.push_back(proxyAnswer.value());
            }
        }
    }
    // 如果没有开启代理功能，则每个请求都使用默认返回
    else
    {
        std::cout << "\nUse Default Response -------- \n";
        for (const auto question : questions)
        {
            DNSAnswer defaultAnswer = DNSAnswer::createDefaultAnswer(question);
            answers.push_back(defaultAnswer);
        }
    }

    std::cout << "\nSerialize Response Data -------- \n";
    // 5. 构造返回数据
    std::vector<uint8_t> responseData;
    // 头信息
    header.setQueryFlag(false);
    header.setAnswerCount(answers.size());
    std::array<uint8_t, 12> headerData = header.serialize();
    responseData.insert(responseData.end(), headerData.begin(), headerData.end());
    // 问题信息
    std::vector<uint8_t> questionsData;
    for (const auto question : questions)
    {
        std::vector<uint8_t> questionData = question.serialize();
        questionsData.insert(questionsData.end(), questionData.begin(), questionData.end());
    }
    responseData.insert(responseData.end(), questionsData.begin(), questionsData.end());
    // 答案信息
    std::vector<uint8_t> answersData;
    for (const auto answer : answers)
    {
        std::vector<uint8_t> answerData = answer.serialize();
        answersData.insert(answersData.end(), answerData.begin(), answerData.end());
    }
    responseData.insert(responseData.end(), answersData.begin(), answersData.end());

    // Send response
    if (sendto(udpSocket, responseData.data(), responseData.size(), 0,
               reinterpret_cast<struct sockaddr *>(&clientAddress), sizeof(clientAddress)) == -1)
    {
        perror("Failed to send response");
    }
    std::cout << "\n ======== Request End  ======== \n";
}
