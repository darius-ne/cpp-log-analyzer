#ifndef DETECTIONRULE_HPP
#define DETECTIONRULE_HPP

#include <unordered_map>
#include <string>
#include <vector>
#include "LogEvent.hpp"

class DetectionRule
{
public:
    virtual ~DetectionRule() = default;
    virtual void inspect(const LogEvent &event) = 0;
    virtual std::vector<std::string> getAlerts() const = 0;
};

class BruteForceRule : public DetectionRule
{
    int threshold;
    std::unordered_map<std::string, int> failedAttempts;

public:
    explicit BruteForceRule(int threshold = 5) : threshold{threshold} {}
    void inspect(const LogEvent &event) override;
    std::vector<std::string> getAlerts() const override;
};

class SudoAbuseRule : public DetectionRule
{
    std::vector<std::string> alerts;

public:
    void inspect(const LogEvent &event) override;
    std::vector<std::string> getAlerts() const override;
};
#endif