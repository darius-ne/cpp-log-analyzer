#ifndef ANALYZER_HPP
#define ANALYZER_HPP

#include <memory>
#include <vector>
#include <string>
#include "DetectionRule.hpp"
#include "LogParser.hpp"

class Analyzer
{
    std::unique_ptr<LogParser> parser;
    std::vector<std::unique_ptr<DetectionRule>> rules;

public:
    explicit Analyzer(std::unique_ptr<LogParser> p);
    void addRule(std::unique_ptr<DetectionRule> r);
    void analyzeFile(const std::string &filePath);
    std::vector<std::vector<std::string>> getAllAlerts() const;
};

#endif