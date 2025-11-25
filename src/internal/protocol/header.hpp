#ifndef DNS_HEADER_HPP
#define DNS_HEADER_HPP

#include <cstdint>
#include <array>
#include <cstring>
#include <bitset>
#include <netinet/in.h>

struct Header
{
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

class HeaderHelper
{
public:
    // 将位字段结构体序列化为网络字节流
    static std::array<uint8_t, 12> serializeToNetwork(const Header &header)
    {
        std::array<uint8_t, 12> buffer;

        // 第一个 uint32_t 包含所有标志位
        // 需要按网络字节序（大端）组织
        uint16_t flags = 0;
        flags |= (header.qr & 1) << 15;
        flags |= (header.opcode & 0xF) << 11;
        flags |= (header.aa & 1) << 10;
        flags |= (header.tc & 1) << 9;
        flags |= (header.rd & 1) << 8;
        flags |= (header.ra & 1) << 7;
        flags |= (header.z & 0x7) << 4;
        flags |= (header.rcode & 0xF);

        // 按网络字节序写入
        uint16_t id_net = htons(header.id);
        std::memcpy(buffer.data() + 0, &id_net, 2);

        uint16_t flags_net = htons(flags);
        std::memcpy(buffer.data() + 2, &flags_net, 2);

        uint16_t qdcount_net = htons(header.qdcount);
        std::memcpy(buffer.data() + 4, &qdcount_net, 2);

        uint16_t ancount_net = htons(header.ancount);
        std::memcpy(buffer.data() + 6, &ancount_net, 2);

        uint16_t nscount_net = htons(header.nscount);
        std::memcpy(buffer.data() + 8, &nscount_net, 2);

        uint16_t arcount_net = htons(header.arcount);
        std::memcpy(buffer.data() + 10, &arcount_net, 2);

        return buffer;
    }

    static Header serializeFromNetwork(const std::array<uint8_t, 12> &buffer)
    {
        Header header;

        uint16_t id_net;
        std::memcpy(&id_net, buffer.data() + 0, 2);
        header.id = ntohs(id_net);

        uint16_t flags_net;
        std::memcpy(&flags_net, buffer.data() + 2, 2);
        uint16_t flags = ntohs(flags_net);

        header.qr = (flags >> 15) & 0x1;
        header.opcode = (flags >> 11) & 0xF;
        header.aa = (flags >> 10) & 0x1;
        header.tc = (flags >> 9) & 0x1;
        header.rd = (flags >> 8) & 0x1;
        header.ra = (flags >> 7) & 0x1;
        header.z = (flags >> 4) & 0x7;
        header.rcode = flags & 0xF;

        uint16_t qdcount_net;
        std::memcpy(&qdcount_net, buffer.data() + 4, 2);
        header.qdcount = ntohs(qdcount_net);

        uint16_t ancount_net;
        std::memcpy(&ancount_net, buffer.data() + 6, 2);
        header.ancount = ntohs(ancount_net);

        uint16_t nscount_net;
        std::memcpy(&nscount_net, buffer.data() + 8, 2);
        header.nscount = ntohs(nscount_net);

        uint16_t arcount_net;
        std::memcpy(&arcount_net, buffer.data() + 10, 2);
        header.arcount = ntohs(arcount_net);

        return header;
    }
};

#endif // DNS_HEADER_HPP