#include <stdio.h>
#include <iostream>
#include <string>
#include <cstring>
#include <vector>

#include "protocol/header.hpp"
#include "protocol/parser.hpp"
#include "protocol/record_type.hpp"
#include "protocol/class_type.hpp"
#include "protocol/dns_server.hpp"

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

    printf("<<<<<<<< DNS Request Start <<<<<<<<\n");

    buffer[bytesRead] = '\0';
    printf("Received %d bytes\n", bytesRead);

    // read header uint8_t array from buffer
    std::array<uint8_t, 12> headerBytes;
    std::memcpy(headerBytes.data(), buffer, 12);

    Header recvheader = HeaderHelper::serializeFromNetwork(headerBytes);

    printf("Header ID: %u\n", recvheader.id);
    printf("Question Count: %u\n", recvheader.qdcount);

    // start with 12 bytes response, read request label <len><label>

    std::vector<std::string> labels;
    size_t pos = 12;
    while (true)
    {
        uint8_t len = static_cast<uint8_t>(buffer[pos]);
        if (len == 0)
        {
            pos += 1;
            break;
        }
        std::string label(reinterpret_cast<char *>(&buffer[pos + 1]), len);
        labels.push_back(label);
        pos += len + 1;
    }

    for (const auto &label : labels)
    {
        std::cout << "Label: " << label << std::endl;
    }

    // parse question type and class
    uint16_t qtype_net = (static_cast<uint16_t>(buffer[pos])) | static_cast<uint16_t>(buffer[pos + 1] << 8);
    RecordType qtype = RecordTypeHelper::fromNetworkOrder(qtype_net);
    pos += 2;
    uint16_t qclass_net = (static_cast<uint16_t>(buffer[pos])) | static_cast<uint16_t>(buffer[pos + 1] << 8);
    ClassType qclass = ClassTypeHelper::fromNetworkOrder(qclass_net);
    pos += 2;
    std::cout << "Question Type: " << static_cast<uint16_t>(qtype) << std::endl;
    std::cout << "Question Class: " << static_cast<uint16_t>(qclass) << std::endl;

    
    printf("<<<<<<<< DNS Request End  <<<<<<<<\n");

    // create DNS header
    Header dnsHeader;

    std::cout << "Sending response with ID: " << dnsHeader.id << std::endl;

    auto networkBytes = HeaderHelper::serializeToNetwork(dnsHeader);

    std::cout << "Header size of: " << sizeof(networkBytes) << " bytes" << std::endl;

    // Send response
    if (sendto(udpSocket, &networkBytes, sizeof(networkBytes), 0, reinterpret_cast<struct sockaddr *>(&clientAddress), sizeof(clientAddress)) == -1)
    {
        perror("Failed to send response");
    }
}