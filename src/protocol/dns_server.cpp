#include <stdio.h>
#include <iostream>
#include <string>
#include <cstring>
#include <vector>

#include "internal/protocol/header.hpp"
#include "internal/protocol/parser.hpp"
#include "internal/protocol/request.hpp"
#include "internal/protocol/response.hpp"
#include "internal/protocol/record_type.hpp"
#include "internal/protocol/class_type.hpp"
#include "internal/protocol/dns_server.hpp"

DNSServer::DNSServer(int udpSocket)
    : udpSocket(udpSocket), clientAddrLen(sizeof(clientAddress))
{
}

DNSServer::~DNSServer()
{
    close(udpSocket);
}

void DNSServer::resolve()
{
    int bytesRead = recvfrom(udpSocket, buffer, sizeof(buffer), 0,
                             reinterpret_cast<struct sockaddr *>(&clientAddress), &clientAddrLen);
    if (bytesRead == -1)
    {
        perror("Error receiving data");
        return;
    }

    Request request = DNSParser::parseRequest(buffer, bytesRead);

    Response response(request);

    std::vector<uint8_t> responseData = response.serialize();

    // Send response
    if (sendto(udpSocket, responseData.data(), responseData.size(), 0, reinterpret_cast<struct sockaddr *>(&clientAddress), sizeof(clientAddress)) == -1)
    {
        perror("Failed to send response");
    }
}