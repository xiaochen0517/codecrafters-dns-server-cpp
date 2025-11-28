#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <stdio.h>
#include <string>
#include <vector>

#include "internal/commands/command_parser.hpp"
#include "internal/protocol/class_type.hpp"
#include "internal/protocol/dns_server.hpp"
#include "internal/protocol/parser.hpp"
#include "internal/protocol/record_type.hpp"
#include "internal/protocol/request.hpp"
#include "internal/protocol/response.hpp"

DNSServer::DNSServer(int udpSocket) : udpSocket(udpSocket), clientAddrLen(sizeof(clientAddress))
{
}

DNSServer::~DNSServer()
{
    close(udpSocket);
}

bool sendAndReceiveUDP(const char *destIP, int destPort, const char *sendData, const int sendDataSize, char *recvBuffer,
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

void DNSServer::proxyResolver(std::string &resolver, int readSize)
{
    int recvBufferSize = 512;
    char recvBuffer[recvBufferSize];
    size_t endIndex = resolver.find(":");
    std::string ipStr = resolver.substr(0, endIndex);
    int port = std::stoi(resolver.substr(endIndex + 1, resolver.size()));
    sendAndReceiveUDP(ipStr.c_str(), port, buffer, readSize, recvBuffer, recvBufferSize);
    Response response = Response::parse(recvBuffer, recvBufferSize);
    // Send response
    if (sendto(udpSocket, recvBuffer, recvBufferSize, 0, reinterpret_cast<struct sockaddr *>(&clientAddress),
               sizeof(clientAddress)) == -1)
    {
        perror("Failed to send response");
    }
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

    if (!commandInfo.resolver.empty())
    {
        proxyResolver(commandInfo.resolver, bytesRead);
        return;
    }

    Request request = DNSParser::parseRequest(buffer, bytesRead);

    Answer answer;
    answer.labels = request.getQuestions()[0].labels;
    answer.recordType = RecordType::A;
    answer.classType = ClassType::IN;
    answer.ttl = 300;
    answer.rdata = std::string("\x08\x08\x08\x08", 4); // 8.8.8.8

    std::vector<Answer> answers = {answer};
    Response response(request, answers);

    std::vector<uint8_t> responseData = response.serialize();

    // Send response
    if (sendto(udpSocket, responseData.data(), responseData.size(), 0,
               reinterpret_cast<struct sockaddr *>(&clientAddress), sizeof(clientAddress)) == -1)
    {
        perror("Failed to send response");
    }
}
