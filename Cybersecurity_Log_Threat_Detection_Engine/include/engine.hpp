#pragma once
#include "models.hpp"
#include <string>
#include <vector>

namespace cyber {
enum class Matcher { NAIVE, KMP, RABIN_KARP, FINITE_AUTOMATON };
struct DetectionSummary {
    std::vector<Alert> alerts;
    std::size_t comparisons{};
};

bool loadLogsCsv(const std::string& path, std::vector<LogEvent>& logs, std::string& error);
bool loadHostsCsv(const std::string& path, std::vector<Host>& hosts, std::string& error);
bool loadEdgesCsv(const std::string& path, std::vector<HostEdge>& edges, std::string& error);
std::vector<LogEvent> makeDemoLogs();
std::vector<Host> makeDemoHosts();
std::vector<HostEdge> makeDemoEdges();
DetectionSummary detectThreats(const std::vector<LogEvent>& logs, Matcher matcher = Matcher::KMP);
void sortAlertsByRisk(std::vector<Alert>& alerts, bool useMergeSort = true);
int findEventById(const std::vector<LogEvent>& logs, int id);
std::vector<std::pair<int, long long>> shortestPathsFromHost(const std::vector<Host>& hosts,
                                                             const std::vector<HostEdge>& edges,
                                                             int sourceHost);
std::vector<BenchmarkRow> runBenchmarks(const std::vector<LogEvent>& logs);
bool exportAlertsCsv(const std::string& path, const std::vector<Alert>& alerts, std::string& error);
bool exportEventsCsv(const std::string& path, const std::vector<LogEvent>& logs, std::string& error);
bool exportBenchmarksCsv(const std::string& path, const std::vector<BenchmarkRow>& rows, std::string& error);
std::string matcherName(Matcher matcher);
}
