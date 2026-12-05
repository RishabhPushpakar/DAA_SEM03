#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace daa {
using Matrix = std::vector<std::vector<long long>>;

// Sorting and searching
void mergeSort(std::vector<int>& a);
void quickSort(std::vector<int>& a, int low, int high);
int binarySearchIterative(const std::vector<int>& a, int key);
int binarySearchRecursive(const std::vector<int>& a, int key, int low, int high);

// Divide and conquer
struct SubarrayResult { long long sum; int left; int right; };
SubarrayResult maximumSubarrayDivideConquer(const std::vector<int>& a);
long long fastPower(long long base, unsigned long long exponent, long long mod = 0);
int celebrity(const std::vector<std::vector<int>>& knows);
Matrix classicalMultiply(const Matrix& a, const Matrix& b);
Matrix strassenMultiply(const Matrix& a, const Matrix& b);

// Greedy
struct Interval { int id; int start; int finish; };
std::vector<Interval> activitySelection(std::vector<Interval> items);
int intervalPartitioningRooms(std::vector<Interval> items);
std::map<char, std::string> huffmanCodes(const std::map<char, int>& frequencies);

// Graph algorithms. Vertices are numbered 0..n-1.
struct WeightedEdge { int u; int v; int weight; };
struct PathResult { std::vector<long long> distance; std::vector<int> parent; };
PathResult dijkstra(int n, const std::vector<WeightedEdge>& edges, int source);
long long primMST(int n, const std::vector<WeightedEdge>& edges);
long long kruskalMST(int n, std::vector<WeightedEdge> edges);
std::vector<long long> bellmanFord(int n, const std::vector<WeightedEdge>& edges, int source, bool& hasNegativeCycle);
Matrix floydWarshall(Matrix distances);

// Dynamic programming and exact search
int knapsack01(const std::vector<int>& weights, const std::vector<int>& values, int capacity);
long long matrixChainMinimumCost(const std::vector<int>& dimensions);
int longestCommonSubsequence(const std::string& a, const std::string& b);
long long optimalBSTCost(const std::vector<int>& successfulFrequencies);
long long boundedTSP(const Matrix& cost, int start = 0); // exact for n <= 15
std::vector<std::vector<int>> solveNQueens(int n);
bool subsetSum(const std::vector<int>& values, int target);
bool subsetSumBacktracking(const std::vector<int>& values, int target);

enum class SearchOrder { FIFO, LIFO, LEAST_COST };
struct BranchBoundResult { int bestValue; std::vector<int> selectedIndices; std::uint64_t expandedNodes; };
BranchBoundResult branchAndBoundKnapsack(const std::vector<int>& weights,
                                         const std::vector<int>& values,
                                         int capacity, SearchOrder order);

// Network flow and matching
int fordFulkersonMaxFlow(const std::vector<std::vector<int>>& capacity, int source, int sink);
int maximumBipartiteMatching(const std::vector<std::vector<int>>& adjacency, int rightCount);

// Number theory and pattern matching. Matchers return every starting position.
long long chineseRemainder(const std::vector<long long>& remainders,
                           const std::vector<long long>& moduli);
std::vector<int> naiveMatch(const std::string& text, const std::string& pattern);
std::vector<int> rabinKarpMatch(const std::string& text, const std::string& pattern);
std::vector<int> finiteAutomatonMatch(const std::string& text, const std::string& pattern);
std::vector<int> kmpMatch(const std::string& text, const std::string& pattern);
}
