#ifndef DNS_LABEL_HPP
#define DNS_LABEL_HPP

#include <stdint.h>
#include <string>
#include <vector>

class LabelParser
{
  public:
    static std::vector<std::string> parse(char *data, int &startPos);
};

#endif // DNS_LABEL_HPP
