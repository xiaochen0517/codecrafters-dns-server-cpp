#include "internal/protocol/answer.hpp"

std::vector<uint8_t> AnswerHelper::serializeToNetwork(const Answer &answer)
{
    std::vector<uint8_t> buffer;

    // Serialize labels
    for (const auto &label : answer.labels)
    {
        buffer.push_back(static_cast<uint8_t>(label.size()));
        buffer.insert(buffer.end(), label.begin(), label.end());
    }
    buffer.push_back(0); // End of labels

    // Serialize record type
    uint16_t typeNet = htons(static_cast<uint16_t>(answer.recordType));
    buffer.push_back(reinterpret_cast<uint8_t *>(&typeNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&typeNet)[1]);

    // Serialize class type
    uint16_t classNet = ClassTypeHelper::toNetworkOrder(answer.classType);
    buffer.push_back(reinterpret_cast<uint8_t *>(&classNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&classNet)[1]);

    // Serialize TTL
    uint32_t ttlNet = htonl(answer.ttl);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[1]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[2]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&ttlNet)[3]);

    // Serialize RDATA length and RDATA
    uint16_t rdataLen = static_cast<uint16_t>(answer.rdata.size());
    uint16_t rdataLenNet = htons(rdataLen);
    buffer.push_back(reinterpret_cast<uint8_t *>(&rdataLenNet)[0]);
    buffer.push_back(reinterpret_cast<uint8_t *>(&rdataLenNet)[1]);

    buffer.insert(buffer.end(), answer.rdata.begin(), answer.rdata.end());

    return buffer;
}