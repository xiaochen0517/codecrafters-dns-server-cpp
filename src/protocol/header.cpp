#include <iostream>

#include "internal/protocol/header.hpp"

DNSHeader DNSHeader::createProxyHeader()
{
    DNSHeader header;

    // 第一组（32 bits）
    header.id = 1234;  // 16 bits packet identifier
    header.qr = 0;     // 1 bit query/response flag
    header.opcode = 0; // 4 bits operation code
    header.aa = 0;     // 1 bit authoritative answer
    header.tc = 0;     // 1 bit truncation
    header.rd = 1;     // 1 bit recursion desired
    header.ra = 0;     // 1 bit recursion available
    header.z = 0;      // 3 bits reserved
    header.rcode = 0;  // 4 bits response code

    // 第二组（64 bits = 4 个 16 bits）
    header.qdcount = 1; // 16 bits question count
    header.ancount = 0; // 16 bits answer record count
    header.nscount = 0; // 16 bits authority record count
    header.arcount = 0; // 16 bits additional record count

    return header;
}

DNSHeader DNSHeader::deserialize(const char *data)
{
    DNSHeader header;

    uint16_t id_net;
    std::memcpy(&id_net, data + 0, 2);
    header.id = ntohs(id_net);
    std::cout << "[D] Header ID: " << header.id << "\n";

    uint16_t flags_net;
    std::memcpy(&flags_net, data + 2, 2);
    uint16_t flags = ntohs(flags_net);

    header.qr = (flags >> 15) & 0x1;
    std::cout << "[D] Header Query/Response Flag: " << header.qr << "\n";
    header.opcode = (flags >> 11) & 0xF;
    std::cout << "[D] Header Operation Code: " << header.opcode << "\n";
    header.aa = (flags >> 10) & 0x1;
    std::cout << "[D] Header Authoritative Answer: " << header.aa << "\n";
    header.tc = (flags >> 9) & 0x1;
    std::cout << "[D] Header TrunCation: " << header.tc << "\n";
    header.rd = (flags >> 8) & 0x1;
    std::cout << "[D] Header Recursion Desired: " << header.rd << "\n";
    header.ra = (flags >> 7) & 0x1;
    std::cout << "[D] Header Recursion Available: " << header.ra << "\n";
    header.z = (flags >> 4) & 0x7;
    std::cout << "[D] Header Reserved: " << header.z << "\n";
    header.rcode = flags & 0xF;
    std::cout << "[D] Header Response code: " << header.rcode << "\n";

    uint16_t qdcount_net;
    std::memcpy(&qdcount_net, data + 4, 2);
    header.qdcount = ntohs(qdcount_net);
    std::cout << "[D] Header Question Count: " << header.qdcount << "\n";

    uint16_t ancount_net;
    std::memcpy(&ancount_net, data + 6, 2);
    header.ancount = ntohs(ancount_net);
    std::cout << "[D] Header Answer Count: " << header.ancount << "\n";

    uint16_t nscount_net;
    std::memcpy(&nscount_net, data + 8, 2);
    header.nscount = ntohs(nscount_net);
    std::cout << "[D] Header Authority Count: " << header.nscount << "\n";

    uint16_t arcount_net;
    std::memcpy(&arcount_net, data + 10, 2);
    header.arcount = ntohs(arcount_net);
    std::cout << "[D] Header Additional Record Count: " << header.arcount << "\n";

    return header;
}

std::array<uint8_t, 12> DNSHeader::serialize() const
{
    std::array<uint8_t, 12> buffer;

    // 第一个 uint32_t 包含所有标志位
    // 需要按网络字节序（大端）组织
    uint16_t flags = 0;
    flags |= (this->qr & 1) << 15;
    flags |= (this->opcode & 0xF) << 11;
    flags |= (this->aa & 1) << 10;
    flags |= (this->tc & 1) << 9;
    flags |= (this->rd & 1) << 8;
    flags |= (this->ra & 1) << 7;
    flags |= (this->z & 0x7) << 4;
    flags |= (this->rcode & 0xF);

    // 按网络字节序写入
    uint16_t id_net = htons(this->id);
    std::memcpy(buffer.data(), &id_net, 2);
    std::cout << "[S] Header ID: " << this->id << "\n";
    std::cout << "[S] Header Query/Response Flag: " << this->qr << "\n";
    std::cout << "[S] Header Operation Code: " << this->opcode << "\n";
    std::cout << "[S] Header Authoritative Answer: " << this->aa << "\n";
    std::cout << "[S] Header TrunCation: " << this->tc << "\n";
    std::cout << "[S] Header Recursion Desired: " << this->rd << "\n";
    std::cout << "[S] Header Recursion Available: " << this->ra << "\n";
    std::cout << "[S] Header Reserved: " << this->z << "\n";
    std::cout << "[S] Header Response code: " << this->rcode << "\n";

    uint16_t flags_net = htons(flags);
    std::memcpy(buffer.data() + 2, &flags_net, 2);

    uint16_t qdcount_net = htons(this->qdcount);
    std::memcpy(buffer.data() + 4, &qdcount_net, 2);
    std::cout << "[S] Header Question Count: " << this->qdcount << "\n";

    uint16_t ancount_net = htons(this->ancount);
    std::memcpy(buffer.data() + 6, &ancount_net, 2);
    std::cout << "[S] Header Answer Count: " << this->ancount << "\n";

    uint16_t nscount_net = htons(this->nscount);
    std::memcpy(buffer.data() + 8, &nscount_net, 2);
    std::cout << "[S] Header Authority Count: " << this->nscount << "\n";

    uint16_t arcount_net = htons(this->arcount);
    std::memcpy(buffer.data() + 10, &arcount_net, 2);
    std::cout << "[S] Header Additional Record Count: " << this->arcount << "\n";

    return buffer;
}
