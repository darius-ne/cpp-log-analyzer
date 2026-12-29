#ifndef LOG_EVENT_HPP
#define LOG_EVENT_HPP

#include <string>

struct LogEvent
{
    std::string timestamp;
    std::string host;
    std::string service;
    std::string pid;
    std::string message;
    std::string srcIp;
};

#endif