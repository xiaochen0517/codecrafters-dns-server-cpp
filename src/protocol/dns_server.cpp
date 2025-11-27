#include <cstring>
#include <stdio.h>
#include <string>
#include <vector>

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

void DNSServer::resolve()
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
