#ifndef NDS_COMMAND_HPP
#define NDS_COMMAND_HPP

#include <stdint.h>
#include <string>

struct CommandInfo
{
std::string resolver;
};

class CommandParser
{
  public:
    CommandParser() {};
    ~CommandParser() {};

    static CommandInfo parse(int argc, char *argv[]);

};

#endif // NDS_COMMAND_HPP
