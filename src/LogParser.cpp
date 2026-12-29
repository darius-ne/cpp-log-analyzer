#include "LogParser.hpp"
#include <regex>

std::optional<LogEvent> SSHLogParser::parseLine(const std::string &line) const
{
    if (line.empty())
        return std::nullopt;
    static const std::regex logPattern(R"(^([A-Z][a-z]{2}\s+\d{1,2}\s+\d{2}:\d{2}:\d{2})\s+([A-Za-z0-9-_]+)\s+([A-Za-z0-9-_]+)(\[\d+\]):\s+(.*)$)");
    std::smatch match;
    if (!std::regex_match(line, match, logPattern))
        return std::nullopt;
    LogEvent event;
    event.timestamp = match[1].str();
    event.host = match[2].str();
    event.service = match[3].str();
    event.pid = match[4].str();
    event.message = match[5].str();
    static const std::regex ipv4Pattern(R"(\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3})");
    std::smatch ipMatch;
    if (std::regex_search(event.message, ipMatch, ipv4Pattern))
        event.srcIp = ipMatch[0].str();
    return event;
}