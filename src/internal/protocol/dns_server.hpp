#ifndef DNS_SERVER_HPP
#define DNS_SERVER_HPP

#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include "internal/commands/command_parser.hpp"

class DNSServer
{
  public:
    DNSServer(int udpSocket);
    ~DNSServer();

    void proxyResolver(std::string &resolver, int readSize);
    void resolve(CommandInfo &commandInfo);

  private:
    int udpSocket;
    char buffer[512];
    sockaddr_in clientAddress;
    socklen_t clientAddrLen;
};

#endif // DNS_SERVER_HPP
