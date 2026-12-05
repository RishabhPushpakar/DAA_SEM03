#include "algorithms.hpp"
#include "engine.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <fstream>
#include <filesystem>
int main(){
    using namespace daa;
    std::vector<int>a{9,2,7,1,5};mergeSort(a);assert(std::is_sorted(a.begin(),a.end()));assert(binarySearchIterative(a,7)>=0);assert(binarySearchRecursive(a,5,0,4)>=0);assert(binarySearchIterative(a,99)==-1);
    auto m=maximumSubarrayDivideConquer({-2,1,-3,4,-1,2,1,-5,4});assert(m.sum==6&&m.left==3&&m.right==6);assert(fastPower(2,10)==1024);assert(fastPower(3,13,100)==23);
    assert(celebrity({{0,1,1},{0,0,0},{0,1,0}})==1);
    Matrix x{{1,2},{3,4}},y{{5,6},{7,8}};assert(classicalMultiply(x,y)==strassenMultiply(x,y));
    Matrix bigA(64,std::vector<long long>(64)),bigB(64,std::vector<long long>(64));
    for(int i=0;i<64;++i)for(int j=0;j<64;++j){bigA[i][j]=(i*3+j*7)%11;bigB[i][j]=(i*5+j*2)%13;}
    assert(classicalMultiply(bigA,bigB)==strassenMultiply(bigA,bigB));
    assert(activitySelection({{1,1,3},{2,2,5},{3,4,6},{4,6,7}}).size()==3);assert(intervalPartitioningRooms({{1,1,4},{2,2,5},{3,5,7}})==2);assert(huffmanCodes({{'a',5},{'b',9},{'c',12},{'d',13},{'e',16},{'f',45}}).size()==6);
    auto d=dijkstra(4,{{0,1,4},{0,2,1},{2,1,2},{1,3,1},{2,3,5}},0);assert(d.distance[3]==4);assert(primMST(4,{{0,1,1},{1,2,2},{2,3,3},{0,3,10}})==6);assert(kruskalMST(4,{{0,1,1},{1,2,2},{2,3,3},{0,3,10}})==6);
    bool neg=false;auto bf=bellmanFord(3,{{0,1,4},{0,2,5},{1,2,-2}},0,neg);assert(!neg&&bf[2]==2);auto fw=floydWarshall({{0,3,99},{99,0,2},{99,99,0}});assert(fw[0][2]==5);
    assert(knapsack01({2,3,4,5},{3,4,5,8},7)==11);assert(matrixChainMinimumCost({40,20,30,10,30})==26000);assert(longestCommonSubsequence("AGGTAB","GXTXAYB")==4);assert(optimalBSTCost({34,8,50})==142);assert(boundedTSP({{0,10,15,20},{10,0,35,25},{15,35,0,30},{20,25,30,0}})==80);
    assert(solveNQueens(4).size()==2);assert(subsetSum({3,34,4,12,5,2},9));assert(subsetSumBacktracking({3,34,4,12,5,2},9));assert(!subsetSumBacktracking({2,4,6},5));for(auto order:{SearchOrder::FIFO,SearchOrder::LIFO,SearchOrder::LEAST_COST})assert(branchAndBoundKnapsack({2,3,4,5},{3,4,5,8},7,order).bestValue==11);
    assert(fordFulkersonMaxFlow({{0,3,2,0},{0,0,1,2},{0,0,0,3},{0,0,0,0}},0,3)==5);assert(maximumBipartiteMatching({{0,1},{0},{1,2}},3)==3);assert(chineseRemainder({2,3,2},{3,5,7})==23);
    std::string t="ABABDABACDABABCABAB",p="ABABCABAB";auto expected=naiveMatch(t,p);assert(kmpMatch(t,p)==expected);assert(rabinKarpMatch(t,p)==expected);assert(finiteAutomatonMatch(t,p)==expected);
    auto logs=cyber::makeDemoLogs();auto detection=cyber::detectThreats(logs);assert(!detection.alerts.empty());
    for(auto matcher:{cyber::Matcher::NAIVE,cyber::Matcher::KMP,cyber::Matcher::RABIN_KARP,cyber::Matcher::FINITE_AUTOMATON})assert(cyber::detectThreats(logs,matcher).alerts.size()==detection.alerts.size());
    std::vector<cyber::LogEvent> unsorted{{20,1,1,2,80,1,"A","a"},{10,2,1,2,80,1,"B","b"}};assert(cyber::findEventById(unsorted,10)==1);assert(cyber::findEventById(unsorted,50)==-1);
    std::vector<cyber::LogEvent> normal;for(int i=0;i<8;++i)normal.push_back({i+1,100+i*10,1,2,443,1,"LOGIN_SUCCESS","ordinary successful login"});assert(cyber::detectThreats(normal).alerts.empty());
    auto bench=cyber::runBenchmarks(logs);assert(bench.size()==6);for(auto&r:bench)assert(r.estimatedAuxiliaryBytes>0 || r.strategy=="Naive Matching");
    std::string root=std::filesystem::exists("data/sample_logs.csv")?"data/":"../data/";
    std::vector<cyber::LogEvent> loaded;std::string error;
    assert(cyber::loadLogsCsv(root+"sample_logs.csv",loaded,error));assert(loaded.size()==282);
    std::vector<cyber::Host> hosts;std::vector<cyber::HostEdge> edges;
    assert(cyber::loadHostsCsv(root+"hosts.csv",hosts,error));assert(cyber::loadEdgesCsv(root+"edges.csv",edges,error));
    auto path=cyber::shortestPathsFromHost(hosts,edges,1);assert(path.size()==8);
    std::vector<cyber::LogEvent> normalScenario,shockScenario,stressScenario;
    assert(cyber::loadLogsCsv(root+"scenario_normal.csv",normalScenario,error));assert(cyber::detectThreats(normalScenario).alerts.empty());
    assert(cyber::loadLogsCsv(root+"scenario_shock.csv",shockScenario,error));assert(cyber::detectThreats(shockScenario).alerts.size()==5);
    assert(cyber::loadLogsCsv(root+"stress_logs.csv",stressScenario,error));assert(stressScenario.size()==10000);assert(cyber::detectThreats(stressScenario).alerts.size()==47);
    {std::ofstream bad("invalid_test.csv");bad<<"event_id,timestamp,source_host,destination_host,destination_port,severity,event_type,message\n1,abc,1,2,443,2,LOGIN,broken\n";}
    std::vector<cyber::LogEvent> rejected;assert(!cyber::loadLogsCsv("invalid_test.csv",rejected,error));std::filesystem::remove("invalid_test.csv");
    std::cout<<"All unit and integration checks passed. Algorithms, CSV validation, all 3 scenarios and threat engine validated.\n";
}
