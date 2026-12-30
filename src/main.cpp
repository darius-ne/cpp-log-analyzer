#include "Analyzer.hpp"
#include "DetectionRule.hpp"
#include "LogParser.hpp"
#include "LogEvent.hpp"
#include <memory>
#include <iostream>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Example of use: " << std::endl
                  << argv[0] << " [/path/to/file]" << std::endl;
        return 1;
    }
    try
    {
        std::unique_ptr<LogParser> parser = std::make_unique<SSHLogParser>();
        std::unique_ptr<DetectionRule> rule_1 = std::make_unique<SudoAbuseRule>();
        std::unique_ptr<DetectionRule> rule_2 = std::make_unique<BruteForceRule>(3);
        Analyzer analyzer(std::move(parser));
        analyzer.addRule(std::move(rule_1));
        analyzer.addRule(std::move(rule_2));
        analyzer.analyzeFile(argv[1]);
        auto alerts = analyzer.getAllAlerts();
        for (const auto &i : alerts)
            for (const auto &j : i)
                std::cout << j << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}