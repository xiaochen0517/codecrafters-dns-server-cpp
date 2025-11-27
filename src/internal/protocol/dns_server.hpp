#ifndef DNS_SERVER_HPP
#define DNS_SERVER_HPP

#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

class DNSServer
{
  public:
    DNSServer(int udpSocket);
    ~DNSServer();

    void resolve();

  private:
    int udpSocket;
    char buffer[512];
    sockaddr_in clientAddress;
    socklen_t clientAddrLen;
};

#endif // DNS_SERVER_HPP
