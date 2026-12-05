#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace cyber {
struct LogEvent {
    int id{};
    std::int64_t timestamp{};
    int sourceHost{};
    int destinationHost{};
    int destinationPort{};
    int severity{};                 // 1 (low) to 5 (critical)
    std::string eventType;
    std::string message;
};

struct Alert {
    int id{};
    std::int64_t timestamp{};
    std::string category;
    int sourceHost{};
    int destinationHost{};
    int severity{};
    int eventCount{};
    int riskScore{};                // prioritization score, not a probability
    std::string rule;
    std::string evidence;
    std::string recommendation;
    std::vector<int> evidenceEventIds;
};

struct Host {
    int id{};
    std::string name;
    bool critical{};
};

struct HostEdge {
    int from{};
    int to{};
    int cost{};                     // abstract movement cost, not a physical distance
};

struct BenchmarkRow {
    std::string operation;
    std::string strategy;
    std::size_t inputSize{};
    double milliseconds{};
    std::uint64_t operations{};
    std::size_t estimatedAuxiliaryBytes{};
    std::string note;
};
}
