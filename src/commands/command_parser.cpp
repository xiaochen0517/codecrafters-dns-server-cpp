#include <format>
#include <regex>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "internal/commands/command_parser.hpp"

CommandInfo CommandParser::parse(int argc, char *argv[])
{
    std::regex addressPattern(R"(^(\d{1,3}\.){3}\d{1,3}:\d{1,5}$)");
    std::span<char *> args(argv, argc);

    std::vector<std::string_view> params;
    for (const auto arg : args)
    {
        std::string_view arg_str(arg);
        printf("Command Info: %s\n", arg);
        params.push_back(arg_str);
    }

    CommandInfo commandInfo;
    for (size_t index = 1; index < params.size(); index++)
    {
        std::string_view param = params.at(index);
        if (!param.starts_with("--"))
        {
            throw std::runtime_error("Params must be starts with --");
        }
        if (!("--resolver" == param))
        {
            throw std::runtime_error(std::format("Params not suppert: {}\n", param));
        }
        if (index == params.size() - 1)
        {
            throw std::runtime_error("Param '--resolver' must have a value");
        }
        std::string_view value = params.at(++index);
        std::string value_str = std::string(value);
        printf("resolver value: %s\n", value_str.c_str());
        if (!std::regex_match(value_str, addressPattern))
        {
            throw std::runtime_error("Param '--resolver' value mast be ip:port");
        }
        commandInfo.resolver = value_str;
    }
    return commandInfo;
}
