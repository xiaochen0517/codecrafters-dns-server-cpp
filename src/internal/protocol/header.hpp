#ifndef DNS_HEADER_HPP
#define DNS_HEADER_HPP

#include <array>
#include <cstdint>
#include <cstring>
#include <netinet/in.h>

class DNSHeader
{
  public:
    DNSHeader() {};
    ~DNSHeader() {};

    static DNSHeader createProxyHeader();

    static DNSHeader deserialize(const char *data);

    std::array<uint8_t, 12> serialize() const;

    void setQueryFlag(bool isQuery)
    {
        this->qr = !isQuery;
    }
    uint32_t getOperationCode()
    {
        return this->opcode;
    }
    void setResponseCode(uint32_t rcode)
    {
        this->rcode = rcode;
    }
    uint16_t getQuestionCount()
    {
        return this->qdcount;
    }
    uint16_t getAnswerCount()
    {
        return this->ancount;
    }
    void setAnswerCount(size_t size)
    {
        this->ancount = size;
    }

  private:
    // 第一组（32 bits）
    uint32_t id : 16 = 1234; // 16 bits packet identifier
    uint32_t qr : 1 = 1;     // 1 bit query/response flag
    uint32_t opcode : 4 = 0; // 4 bits operation code
    uint32_t aa : 1 = 0;     // 1 bit authoritative answer
    uint32_t tc : 1 = 0;     // 1 bit truncation
    uint32_t rd : 1 = 0;     // 1 bit recursion desired
    uint32_t ra : 1 = 0;     // 1 bit recursion available
    uint32_t z : 3 = 0;      // 3 bits reserved
    uint32_t rcode : 4 = 0;  // 4 bits response code

    // 第二组（64 bits = 4 个 16 bits）
    uint16_t qdcount : 16 = 0; // 16 bits question count
    uint16_t ancount : 16 = 0; // 16 bits answer record count
    uint16_t nscount : 16 = 0; // 16 bits authority record count
    uint16_t arcount : 16 = 0; // 16 bits additional record count
};

#endif // DNS_HEADER_HPP
