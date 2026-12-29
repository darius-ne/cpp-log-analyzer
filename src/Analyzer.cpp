#include "Analyzer.hpp"
#include <fstream>
#include <utility>
#include <stdexcept>

Analyzer::Analyzer(std::unique_ptr<LogParser> p)
{
    parser = std::move(p);
}

void Analyzer::addRule(std::unique_ptr<DetectionRule> r)
{
    rules.push_back(std::move(r));
}

void Analyzer::analyzeFile(const std::string &filePath)
{
    std::ifstream logStream(filePath);
    if (!logStream.is_open())
        throw std::runtime_error("Can't open file: " + filePath);
    std::string line;
    while (std::getline(logStream, line))
    {
        std::optional<LogEvent> event = parser->parseLine(line);
        if (!event)
            continue;
        for (const auto &rule : rules)
        {
            rule->inspect(*event);
        }
    }
    logStream.close();
}

std::vector<std::vector<std::string>> Analyzer::getAllAlerts() const
{
    std::vector<std::vector<std::string>> allAlerts;
    for (const auto &rule : rules)
    {
        allAlerts.push_back(rule->getAlerts());
    }
    return allAlerts;
}