#include "DetectionRule.hpp"

void BruteForceRule::inspect(const LogEvent &event)
{
    if (event.srcIp.empty())
        return;
    if (event.message.find("Failed password") != std::string::npos || event.message.find("Invalid user") != std::string::npos)
    {
        failedAttempts[event.srcIp]++;
    }
}

std::vector<std::string> BruteForceRule::getAlerts() const
{
    std::vector<std::string> tmpAlerts;
    for (const auto &[ip, count] : failedAttempts)
    {
        if (count >= threshold)
        {
            std::string alert = "[HIGH] SSH brute-force detected from " + ip + " (" + std::to_string(count) + " failed attempts)";
            tmpAlerts.push_back(alert);
        }
    }
    return tmpAlerts;
}

void SudoAbuseRule::inspect(const LogEvent &event)
{
    if (event.service != "sudo")
        return;
    if (event.message.find("user NOT in sudoers") != std::string::npos || event.message.find("authentication failure") != std::string::npos)
    {
        std::string alert = "[MEDIUM] Sudo abuse on " + event.host + " at " + event.timestamp + ": " + event.message;
        alerts.push_back(alert);
    }
}

std::vector<std::string> SudoAbuseRule::getAlerts() const
{
    return alerts;
}