#include "internal/protocol/label.hpp"

std::vector<std::string> LabelParser::parse(char *data, int &startPos)
{
    std::vector<std::string> labels;
    while (true)
    {
        uint8_t len = static_cast<uint8_t>(data[startPos]);
        // 检查是否已经解析完成处于末尾
        if (len == 0)
        {
            startPos += 1;
            break;
        }
        // 检查前两个bit是否为1
        else if ((len & 0xC0) == 0xC0)
        {
            // 发现指针压缩，需要解析指定数据
            // 由于指针由前一个的后 6 位与下一个8位合并组成，获取下一个 8 位内容并进行合并
            startPos += 1;
            uint8_t halfPointer = static_cast<uint8_t>(data[startPos]);
            uint16_t pointer = ((len & 0x3F) << 8) | halfPointer;
            int compStartPos = static_cast<int>(pointer);
            // 递归解析
            std::vector<std::string> compLabels = LabelParser::parse(data, compStartPos);
            labels.insert(labels.end(), compLabels.begin(), compLabels.end());
            startPos += 1;
            break;
        }
        // 如果既不是末尾也不是指针，则截取对应长度的字符串加入到 labels
        else
        {
            std::string label(reinterpret_cast<char *>(&data[startPos + 1]), len);
            labels.push_back(label);
            startPos += len + 1;
        }
    }
    return labels;
}
