#ifndef LOG_PARSER_HPP
#define LOG_PARSER_HPP

#include <optional>
#include <string>
#include "LogEvent.hpp"

class LogParser
{
public:
    virtual ~LogParser() = default;
    virtual std::optional<LogEvent> parseLine(const std::string &line) const = 0;
};

class SSHLogParser : public LogParser
{
public:
    std::optional<LogEvent> parseLine(const std::string &line) const override;
};
#endif