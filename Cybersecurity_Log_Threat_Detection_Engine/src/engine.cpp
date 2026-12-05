#include "engine.hpp"
#include "algorithms.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cctype>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <unordered_map>

namespace cyber {
namespace {
std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> out; std::string cell; bool quoted=false;
    for(size_t i=0;i<line.size();++i){char c=line[i];if(c=='"'){if(quoted&&i+1<line.size()&&line[i+1]=='"'){cell+='"';++i;}else quoted=!quoted;}else if(c==','&&!quoted){out.push_back(cell);cell.clear();}else cell+=c;}if(!cell.empty()&&cell.back()=='\r')cell.pop_back();out.push_back(cell);return out;
}
std::string upper(std::string s){for(char&c:s)c=(char)std::toupper((unsigned char)c);return s;}
int toInt(const std::string&s){size_t n=0;int v=std::stoi(s,&n);if(n!=s.size())throw std::runtime_error("invalid integer: "+s);return v;}
long long toLong(const std::string&s){size_t n=0;long long v=std::stoll(s,&n);if(n!=s.size())throw std::runtime_error("invalid timestamp: "+s);return v;}
std::string csvQuote(const std::string&s){if(s.find_first_of(",\"\n\r")==std::string::npos)return s;std::string o="\"";for(char c:s){if(c=='"')o+='"';o+=c;}return o+'"';}
int risk(int severity,int count,bool critical){return severity*10+std::min(count,10)*5+(critical?20:0);}
std::string joinIds(const std::vector<int>&ids){std::ostringstream o;for(size_t i=0;i<ids.size();++i){if(i)o<<';';o<<ids[i];}return o.str();}
std::vector<int> runMatcher(const std::string&t,const std::string&p,Matcher m){switch(m){case Matcher::NAIVE:return daa::naiveMatch(t,p);case Matcher::KMP:return daa::kmpMatch(t,p);case Matcher::RABIN_KARP:return daa::rabinKarpMatch(t,p);case Matcher::FINITE_AUTOMATON:return daa::finiteAutomatonMatch(t,p);}return {};}
}

bool loadLogsCsv(const std::string&path,std::vector<LogEvent>&logs,std::string&error){
    std::ifstream in(path);if(!in){error="Cannot open log file: "+path;return false;}std::string line;std::getline(in,line);std::vector<LogEvent>tmp;int row=1;
    try{while(std::getline(in,line)){++row;if(line.empty())continue;auto c=splitCsv(line);if(c.size()!=8)throw std::runtime_error("row "+std::to_string(row)+" must have 8 columns");LogEvent e{toInt(c[0]),toLong(c[1]),toInt(c[2]),toInt(c[3]),toInt(c[4]),toInt(c[5]),c[6],c[7]};if(e.id<=0||e.sourceHost<=0||e.destinationHost<=0||e.destinationPort<0||e.severity<1||e.severity>5)throw std::runtime_error("row "+std::to_string(row)+" contains an out-of-range field");tmp.push_back(std::move(e));}}
    catch(const std::exception&e){error=e.what();return false;}if(tmp.empty()){error="The CSV contains no events";return false;}logs=std::move(tmp);error.clear();return true;
}
bool loadHostsCsv(const std::string&path,std::vector<Host>&hosts,std::string&error){std::ifstream in(path);if(!in){error="Cannot open hosts file: "+path;return false;}std::string l;std::getline(in,l);std::vector<Host>tmp;try{while(std::getline(in,l)){if(l.empty())continue;auto c=splitCsv(l);if(c.size()!=3)throw std::runtime_error("hosts.csv expects 3 columns");tmp.push_back({toInt(c[0]),c[1],c[2]=="1"||upper(c[2])=="TRUE"});}}catch(const std::exception&e){error=e.what();return false;}hosts=std::move(tmp);error.clear();return true;}
bool loadEdgesCsv(const std::string&path,std::vector<HostEdge>&edges,std::string&error){std::ifstream in(path);if(!in){error="Cannot open edges file: "+path;return false;}std::string l;std::getline(in,l);std::vector<HostEdge>tmp;try{while(std::getline(in,l)){if(l.empty())continue;auto c=splitCsv(l);if(c.size()!=3)throw std::runtime_error("edges.csv expects 3 columns");HostEdge e{toInt(c[0]),toInt(c[1]),toInt(c[2])};if(e.cost<0)throw std::runtime_error("edge costs must be non-negative");tmp.push_back(e);}}catch(const std::exception&e){error=e.what();return false;}edges=std::move(tmp);error.clear();return true;}
std::vector<LogEvent> makeDemoLogs(){
    std::vector<LogEvent>v;auto add=[&](int id,long long t,int s,int d,int p,int sev,std::string ty,std::string msg){v.push_back({id,t,s,d,p,sev,std::move(ty),std::move(msg)});};
    long long t=1700000000;
    add(1001,t,1,2,443,1,"LOGIN_SUCCESS","User rao authenticated successfully");
    add(1002,t+5,2,3,5432,1,"DB_QUERY","Routine customer lookup completed");
    add(1003,t+8,4,2,443,1,"LOGIN_SUCCESS","User analyst authenticated successfully");
    add(1004,t+12,1,2,443,2,"FILE_ACCESS","User rao opened policy document");
    for(int i=0;i<6;++i)add(1010+i,t+20+i*7,7,2,443,3,"LOGIN_FAILED","LOGIN_FAILED invalid password for admin from host 7");
    for(int i=0;i<9;++i)add(1020+i,t+100+i*2,5,2,1000+i*7,2,"CONNECTION_ATTEMPT","TCP connection probe to service port");
    add(1030,t+140,1,3,5432,5,"WEB_REQUEST","SQL_INJECTION detected: UNION SELECT username,password FROM users");
    add(1031,t+145,1,3,5432,5,"WEB_REQUEST","Request contained OR 1=1 authentication bypass pattern");
    add(1032,t+170,6,3,5432,4,"PROCESS_ALERT","SUSPICIOUS_POWERSHELL encoded command execution");
    add(1033,t+180,6,3,5432,5,"MALWARE_ALERT","MALWARE signature matched in temporary directory");
    add(1034,t+210,2,3,22,4,"PRIVILEGE_CHANGE","PRIVILEGE_ESCALATION user changed to administrator");
    add(1035,t+240,2,3,22,2,"SSH_CONNECTION","Internal maintenance SSH connection");
    add(1036,t+260,3,4,445,3,"LATERAL_MOVEMENT","Unexpected SMB connection from database host");
    add(1037,t+270,3,4,445,4,"AUTH_ATTEMPT","Repeated internal authentication to file server");
    add(1038,t+300,4,2,443,1,"LOGIN_SUCCESS","User analyst logged out normally");
    add(1039,t+330,1,3,5432,4,"DATA_TRANSFER","DATA_EXFILTRATION outbound transfer volume exceeded baseline");
    add(1040,t+360,8,2,443,1,"LOGIN_SUCCESS","Service account health check completed");
    return v;
}
std::vector<Host> makeDemoHosts(){return {{1,"Employee-Laptop",false},{2,"Authentication-Server",true},{3,"Database-Server",true},{4,"File-Server",true},{5,"External-Test-Node",false},{6,"Web-Server",true},{7,"Unknown-Source",false},{8,"Monitoring-Node",false}};}
std::vector<HostEdge> makeDemoEdges(){return {{1,2,2},{1,6,3},{6,3,1},{2,3,2},{3,4,2},{5,2,1},{7,2,1},{8,2,4},{6,4,4},{2,4,5}};}

DetectionSummary detectThreats(const std::vector<LogEvent>&logs,Matcher matcher){
    DetectionSummary out;int nextId=1;auto hosts=makeDemoHosts();std::set<int>critical;for(auto&h:hosts)if(h.critical)critical.insert(h.id);
    struct Sig{const char*text;const char*category;int severity;const char*rule;const char*recommendation;};
    const Sig sigs[]={
      {"SQL_INJECTION","SQL injection attempt",5,"SIG-001","Block the request and inspect the web application input path"},
      {"UNION SELECT","SQL injection attempt",5,"SIG-001","Block the request and inspect the web application input path"},
      {"OR 1=1","Authentication bypass pattern",5,"SIG-002","Reject the request and review authentication controls"},
      {"PORT_SCAN","Port scanning",4,"SIG-003","Rate-limit the source and inspect exposed services"},
      {"SUSPICIOUS_POWERSHELL","Suspicious command execution",4,"SIG-004","Isolate the endpoint pending process inspection"},
      {"MALWARE","Malware indicator",5,"SIG-005","Quarantine the affected host and preserve evidence"},
      {"PRIVILEGE_ESCALATION","Privilege escalation indicator",5,"SIG-006","Revoke unexpected privilege changes and audit the account"},
      {"DATA_EXFILTRATION","Possible data exfiltration",5,"SIG-007","Review outbound transfer and restrict the destination"}
    };
    std::vector<LogEvent>sorted=logs;std::stable_sort(sorted.begin(),sorted.end(),[](auto&a,auto&b){return a.timestamp<b.timestamp;});
    std::set<std::pair<int,std::string>> emittedRules;
    for(const auto&e:sorted){std::string text=upper(e.eventType+" "+e.message);for(const auto&s:sigs){std::string p=s.text;auto hits=runMatcher(text,p,matcher);out.comparisons+=matcher==Matcher::NAIVE?text.size()*p.size():text.size()+p.size();if(!hits.empty()&&emittedRules.insert({e.id,s.rule}).second){Alert a;a.id=nextId++;a.timestamp=e.timestamp;a.category=s.category;a.sourceHost=e.sourceHost;a.destinationHost=e.destinationHost;a.severity=std::max(e.severity,s.severity);a.eventCount=1;a.riskScore=risk(a.severity,1,critical.count(e.destinationHost)>0);a.rule=s.rule;a.evidence="Event "+std::to_string(e.id)+": "+e.message;a.recommendation=s.recommendation;a.evidenceEventIds={e.id};out.alerts.push_back(std::move(a));}}}
    // Correlate repeated failed authentication attempts per source within a 60-second window.
    std::map<int,std::vector<const LogEvent*>>failed;for(auto&e:sorted)if(upper(e.eventType).find("LOGIN_FAILED")!=std::string::npos||upper(e.message).find("LOGIN_FAILED")!=std::string::npos)failed[e.sourceHost].push_back(&e);
    for(auto&[src,items]:failed){size_t i=0;while(i<items.size()){size_t j=i;while(j<items.size()&&items[j]->timestamp-items[i]->timestamp<=60)++j;if(j-i>=5){std::vector<int>ids;for(size_t k=i;k<j;++k)ids.push_back(items[k]->id);Alert a;a.id=nextId++;a.timestamp=items[j-1]->timestamp;a.category="Brute-force login pattern";a.sourceHost=src;a.destinationHost=items[i]->destinationHost;a.severity=4;a.eventCount=(int)ids.size();a.riskScore=risk(a.severity,a.eventCount,critical.count(a.destinationHost)>0);a.rule="COR-001";a.evidence=std::to_string(ids.size())+" failed login events from host "+std::to_string(src)+" inside 60 seconds; event IDs "+joinIds(ids);a.recommendation="Temporarily rate-limit the source and require account verification";a.evidenceEventIds=ids;out.alerts.push_back(std::move(a));i=j;}else ++i;}}
    // Correlate scans by counting distinct destination ports within 30 seconds.
    std::map<int,std::vector<const LogEvent*>>connections;for(auto&e:sorted)if(upper(e.eventType).find("CONNECTION")!=std::string::npos||upper(e.eventType).find("PROBE")!=std::string::npos)connections[e.sourceHost].push_back(&e);
    for(auto&[src,items]:connections){size_t i=0;while(i<items.size()){size_t j=i;std::set<int>ports;std::vector<int>ids;while(j<items.size()&&items[j]->timestamp-items[i]->timestamp<=30){ports.insert(items[j]->destinationPort);ids.push_back(items[j]->id);++j;}if(ports.size()>=6){Alert a;a.id=nextId++;a.timestamp=items[j-1]->timestamp;a.category="Port-scan behaviour";a.sourceHost=src;a.destinationHost=items[i]->destinationHost;a.severity=4;a.eventCount=(int)ids.size();a.riskScore=risk(a.severity,a.eventCount,critical.count(a.destinationHost)>0);a.rule="COR-002";a.evidence=std::to_string(ports.size())+" distinct destination ports probed within 30 seconds; source host "+std::to_string(src);a.recommendation="Apply connection throttling and review firewall exposure";a.evidenceEventIds=ids;out.alerts.push_back(std::move(a));i=j;}else ++i;}}
    sortAlertsByRisk(out.alerts,true);return out;
}
void sortAlertsByRisk(std::vector<Alert>&a,bool merge){
    auto cmp=[](const Alert&x,const Alert&y){return x.riskScore==y.riskScore?x.timestamp>y.timestamp:x.riskScore>y.riskScore;};
    if(merge){std::vector<Alert>tmp(a.size());std::function<void(int,int)>rec=[&](int l,int r){if(l>=r)return;int m=l+(r-l)/2;rec(l,m);rec(m+1,r);int i=l,j=m+1,k=l;while(i<=m&&j<=r)tmp[k++]=cmp(a[i],a[j])?a[i++]:a[j++];while(i<=m)tmp[k++]=a[i++];while(j<=r)tmp[k++]=a[j++];for(int x=l;x<=r;++x)a[x]=tmp[x];};if(a.size()>1)rec(0,(int)a.size()-1);}
    else std::sort(a.begin(),a.end(),cmp);
}
int findEventById(const std::vector<LogEvent>&logs,int id){
    std::vector<std::pair<int,int>> index; index.reserve(logs.size());
    for(size_t i=0;i<logs.size();++i) index.push_back({logs[i].id,(int)i});
    std::sort(index.begin(),index.end(),[](const auto&a,const auto&b){return a.first<b.first;});
    auto it=std::lower_bound(index.begin(),index.end(),std::make_pair(id,std::numeric_limits<int>::min()));
    return it!=index.end()&&it->first==id?it->second:-1;
}
std::vector<std::pair<int,long long>> shortestPathsFromHost(const std::vector<Host>&hosts,const std::vector<HostEdge>&edges,int source){std::map<int,int>idx;for(size_t i=0;i<hosts.size();++i)idx[hosts[i].id]=(int)i;if(!idx.count(source))throw std::runtime_error("source host does not exist");std::vector<daa::WeightedEdge>e;for(auto&x:edges)if(idx.count(x.from)&&idx.count(x.to))e.push_back({idx[x.from],idx[x.to],x.cost});auto r=daa::dijkstra((int)hosts.size(),e,idx[source]);std::vector<std::pair<int,long long>>out;for(size_t i=0;i<hosts.size();++i)out.push_back({hosts[i].id,r.distance[i]});return out;}
std::vector<BenchmarkRow> runBenchmarks(const std::vector<LogEvent>&logs){
    std::string text;
    for(auto&e:logs){text+=e.eventType;text+=' ';text+=e.message;text+=' ';}
    const std::string pattern="SQL_INJECTION";
    std::vector<BenchmarkRow>rows;
    const auto reference=daa::naiveMatch(text,pattern);
    const std::size_t repeats=logs.size()>5000?3:(logs.size()>1000?20:40);
    for(auto m:{Matcher::NAIVE,Matcher::RABIN_KARP,Matcher::FINITE_AUTOMATON,Matcher::KMP}){
        auto start=std::chrono::steady_clock::now();
        std::size_t matches=0; bool equivalent=true;
        for(std::size_t r=0;r<repeats;++r){auto found=runMatcher(text,pattern,m);matches+=found.size();if(found!=reference)equivalent=false;}
        auto end=std::chrono::steady_clock::now();
        double ms=std::chrono::duration<double,std::milli>(end-start).count();
        std::size_t memory=0;
        if(m==Matcher::KMP) memory=(pattern.size()+1)*sizeof(int);
        else if(m==Matcher::FINITE_AUTOMATON) memory=(pattern.size()+1)*256*sizeof(int);
        else if(m==Matcher::RABIN_KARP) memory=sizeof(long long)*3;
        rows.push_back({"Pattern matching",matcherName(m),logs.size(),ms,
            (std::uint64_t)(text.size()+pattern.size())*repeats,memory,
            std::to_string(repeats)+" identical searches; matches="+std::to_string(matches)+
            "; output equivalent to Naive="+(equivalent?"yes":"NO")+"; memory is an algorithmic estimate"});
    }
    std::vector<int>base;for(auto&e:logs)base.push_back(e.id);
    const int sortRepeats=logs.size()>5000?3:(logs.size()>1000?20:100);
    for(bool useMerge:{true,false}){
        auto start=std::chrono::steady_clock::now(); bool sortedCorrectly=true;
        for(int r=0;r<sortRepeats;++r){auto a=base;if(useMerge)daa::mergeSort(a);else daa::quickSort(a,0,(int)a.size()-1);if(!std::is_sorted(a.begin(),a.end()))sortedCorrectly=false;}
        auto end=std::chrono::steady_clock::now();
        double ms=std::chrono::duration<double,std::milli>(end-start).count();
        std::size_t memory=useMerge?base.size()*sizeof(int):((std::size_t)std::log2(std::max<std::size_t>(2,base.size()))+2)*sizeof(int);
        rows.push_back({"Sorting",useMerge?"Merge Sort":"Quick Sort",base.size(),ms,
            (std::uint64_t)base.size()*sortRepeats,memory,
            std::to_string(sortRepeats)+" identical sorts; sorted output validated="+
            (sortedCorrectly?"yes":"NO")+"; memory is an algorithmic estimate"});
    }
    return rows;
}
bool exportAlertsCsv(const std::string&path,const std::vector<Alert>&a,std::string&error){std::ofstream o(path);if(!o){error="Cannot create "+path;return false;}o<<"alert_id,timestamp,category,source_host,destination_host,severity,event_count,risk_score,rule,evidence,recommendation,evidence_event_ids\n";for(auto&x:a)o<<x.id<<','<<x.timestamp<<','<<csvQuote(x.category)<<','<<x.sourceHost<<','<<x.destinationHost<<','<<x.severity<<','<<x.eventCount<<','<<x.riskScore<<','<<x.rule<<','<<csvQuote(x.evidence)<<','<<csvQuote(x.recommendation)<<','<<csvQuote(joinIds(x.evidenceEventIds))<<'\n';error.clear();return true;}
bool exportEventsCsv(const std::string&path,const std::vector<LogEvent>&a,std::string&error){std::ofstream o(path);if(!o){error="Cannot create "+path;return false;}o<<"event_id,timestamp,source_host,destination_host,destination_port,severity,event_type,message\n";for(auto&x:a)o<<x.id<<','<<x.timestamp<<','<<x.sourceHost<<','<<x.destinationHost<<','<<x.destinationPort<<','<<x.severity<<','<<csvQuote(x.eventType)<<','<<csvQuote(x.message)<<'\n';error.clear();return true;}
bool exportBenchmarksCsv(const std::string&path,const std::vector<BenchmarkRow>&rows,std::string&error){std::ofstream o(path);if(!o){error="Cannot create "+path;return false;}o<<"operation,strategy,input_size,milliseconds,operations,estimated_auxiliary_bytes,note\n";for(auto&r:rows)o<<csvQuote(r.operation)<<','<<csvQuote(r.strategy)<<','<<r.inputSize<<','<<r.milliseconds<<','<<r.operations<<','<<r.estimatedAuxiliaryBytes<<','<<csvQuote(r.note)<<'\n';error.clear();return true;}
std::string matcherName(Matcher m){switch(m){case Matcher::NAIVE:return "Naive Matching";case Matcher::KMP:return "KMP";case Matcher::RABIN_KARP:return "Rabin-Karp";case Matcher::FINITE_AUTOMATON:return "Finite Automaton";}return "Unknown";}
}
