#include "engine.hpp"
#include "algorithms.hpp"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <map>
#include <numeric>
#include <cstdlib>
#include <vector>
#include <utility>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")
#endif

using namespace cyber;

#if !defined(_WIN32) || defined(CYBER_FORCE_CLI)
static void printAlerts(const std::vector<Alert>& alerts){
    std::cout<<"\nALERTS (highest risk first)\n"<<std::string(118,'-')<<"\n";
    std::cout<<std::left<<std::setw(5)<<"ID"<<std::setw(31)<<"CATEGORY"<<std::setw(8)<<"SOURCE"<<std::setw(8)<<"TARGET"<<std::setw(9)<<"SEVERITY"<<std::setw(7)<<"RISK"<<"RULE / EVIDENCE\n";
    for(auto&a:alerts)std::cout<<std::left<<std::setw(5)<<a.id<<std::setw(31)<<a.category.substr(0,29)<<std::setw(8)<<a.sourceHost<<std::setw(8)<<a.destinationHost<<std::setw(9)<<a.severity<<std::setw(7)<<a.riskScore<<a.rule<<" / "<<a.evidence<<"\n";
    std::cout<<"Total alerts: "<<alerts.size()<<"\n";
}
static int runCli(){
    std::vector<LogEvent> logs;std::vector<Alert>alerts;auto hosts=makeDemoHosts();auto edges=makeDemoEdges();
    std::string error; if(!loadLogsCsv("data/sample_logs.csv",logs,error)){logs=makeDemoLogs();std::cout<<"Dataset fallback: "<<error<<"\n";}
    loadHostsCsv("data/hosts.csv",hosts,error); loadEdgesCsv("data/edges.csv",edges,error);
    for(;;){
        std::cout<<"\n==============================================================\n"
                 <<" CYBERSECURITY LOG THREAT DETECTION ENGINE (C++17)\n"
                 <<"==============================================================\n"
                 <<" Loaded events: "<<logs.size()<<" | Current alerts: "<<alerts.size()<<"\n"
                 <<" 1. Display security events\n 2. Detect threats (KMP)\n 3. Compare all pattern-matching algorithms\n"
                 <<" 4. Sort alerts by risk (Merge Sort)\n 5. Search event by ID (Binary Search)\n"
                 <<" 6. Analyze host attack paths (Dijkstra)\n 7. Run algorithm benchmark suite\n"
                 <<" 8. Export alerts to CSV\n 9. Run DAA algorithm showcase\n 10. Load a scenario CSV by path\n 0. Exit\nChoice: ";
        int choice;if(!(std::cin>>choice)){std::cin.clear();std::cin.ignore(10000,'\n');std::cout<<"Invalid input.\n";continue;}
        try{
            if(choice==0)break;
            if(choice==1){for(auto&e:logs)std::cout<<e.id<<" | t="<<e.timestamp<<" | "<<e.sourceHost<<" -> "<<e.destinationHost<<":"<<e.destinationPort<<" | sev="<<e.severity<<" | "<<e.eventType<<" | "<<e.message<<"\n";}
            else if(choice==2){auto r=detectThreats(logs,Matcher::KMP);alerts=std::move(r.alerts);std::cout<<"Detection complete. Pattern checks (estimated): "<<r.comparisons<<"\n";printAlerts(alerts);}
            else if(choice==3){for(auto m:{Matcher::NAIVE,Matcher::RABIN_KARP,Matcher::FINITE_AUTOMATON,Matcher::KMP}){auto r=detectThreats(logs,m);std::cout<<matcherName(m)<<": "<<r.alerts.size()<<" alerts; comparison counter="<<r.comparisons<<"\n";} }
            else if(choice==4){sortAlertsByRisk(alerts,true);printAlerts(alerts);}
            else if(choice==5){int id;std::cout<<"Event ID: ";std::cin>>id;int i=findEventById(logs,id);if(i<0)std::cout<<"Event not found.\n";else{auto it=std::find_if(logs.begin(),logs.end(),[&](auto&e){return e.id==id;});std::cout<<it->id<<" "<<it->eventType<<" "<<it->message<<"\n";}}
            else if(choice==6){int id;std::cout<<"Source host ID (try 1): ";std::cin>>id;for(auto [hid,d]:shortestPathsFromHost(hosts,edges,id)){std::cout<<"Host "<<hid<<" : ";if(d>1000000000000LL)std::cout<<"unreachable\n";else std::cout<<d<<" movement-cost units\n";}}
            else if(choice==7){auto rows=runBenchmarks(logs);std::cout<<"\nBENCHMARK RESULTS (wall-clock time; machine dependent)\n";for(auto&r:rows)std::cout<<std::setw(22)<<std::left<<r.operation<<std::setw(22)<<r.strategy<<" n="<<r.inputSize<<" time="<<std::fixed<<std::setprecision(4)<<r.milliseconds<<" ms | estimated aux memory="<<r.estimatedAuxiliaryBytes<<" bytes | "<<r.note<<"\n";if(exportBenchmarksCsv("results/benchmark_results.csv",rows,error))std::cout<<"Saved results/benchmark_results.csv\n";}
            else if(choice==8){if(alerts.empty())alerts=detectThreats(logs).alerts;if(exportAlertsCsv("results/security_alerts.csv",alerts,error))std::cout<<"Exported results/security_alerts.csv\n";else std::cout<<error<<"\n";}
            else if(choice==9){std::cout<<"DAA showcase:\n";std::cout<<"0/1 Knapsack value (capacity 7): "<<daa::knapsack01({2,3,4,5},{3,4,5,8},7)<<"\n";std::cout<<"LCS(ABCDGH, AEDFHR): "<<daa::longestCommonSubsequence("ABCDGH","AEDFHR")<<"\n";std::cout<<"N-Queens solutions for n=4: "<<daa::solveNQueens(4).size()<<"\n";std::cout<<"CRT x=2 mod 3, x=3 mod 5, x=2 mod 7: "<<daa::chineseRemainder({2,3,2},{3,5,7})<<"\n";auto w=daa::branchAndBoundKnapsack({2,3,4,5},{3,4,5,8},7,daa::SearchOrder::FIFO);auto l=daa::branchAndBoundKnapsack({2,3,4,5},{3,4,5,8},7,daa::SearchOrder::LIFO);auto c=daa::branchAndBoundKnapsack({2,3,4,5},{3,4,5,8},7,daa::SearchOrder::LEAST_COST);std::cout<<"Branch & Bound FIFO/LIFO/least-cost values: "<<w.bestValue<<"/"<<l.bestValue<<"/"<<c.bestValue<<"\n";}
            else if(choice==10){std::string path;std::cout<<"Scenario CSV path (data/scenario_normal.csv, data/scenario_shock.csv, data/stress_logs.csv): ";std::cin>>path;if(loadLogsCsv(path,logs,error)){alerts.clear();std::cout<<"Loaded "<<logs.size()<<" events from "<<path<<"\n";}else std::cout<<"Load failed: "<<error<<"\n";}
            else std::cout<<"Unknown menu option.\n";
        }catch(const std::exception&e){std::cout<<"Operation failed: "<<e.what()<<"\n";}
    }
    std::cout<<"Exiting Cybersecurity Log Threat Detection Engine.\n";return 0;
}
int main(){return runCli();}
#else
namespace {
// -----------------------------------------------------------------------------
// CyberLog modern SOC dashboard (Win32 / GDI)
// The application remains fully native and offline; no web runtime or assets.
// -----------------------------------------------------------------------------
constexpr int ID_LOAD=1001, ID_DETECT=1002, ID_SORT=1003, ID_PATH=1004,
              ID_BENCH=1005, ID_EXPORT=1006, ID_LAB=1007, ID_SCENARIO=1008;
constexpr int SIDEBAR_W=218, MAIN_X=244, RIGHT_MARGIN=24;

const COLORREF C_BG       = RGB(10, 16, 29);
const COLORREF C_SIDEBAR  = RGB(13, 22, 38);
const COLORREF C_PANEL    = RGB(18, 29, 47);
const COLORREF C_PANEL2   = RGB(22, 35, 56);
const COLORREF C_PANEL3   = RGB(26, 42, 66);
const COLORREF C_BORDER   = RGB(42, 59, 82);
const COLORREF C_TEXT     = RGB(231, 239, 249);
const COLORREF C_MUTED    = RGB(135, 154, 179);
const COLORREF C_ACCENT   = RGB(42, 205, 178);
const COLORREF C_BLUE     = RGB(91, 155, 255);
const COLORREF C_AMBER    = RGB(244, 181, 82);
const COLORREF C_RED      = RGB(255, 101, 115);
const COLORREF C_GREEN    = RGB(87, 211, 149);

HWND gWindow=nullptr, gList=nullptr, gScenario=nullptr;
HWND gButtons[7]{};
HFONT gFont=nullptr, gFontBold=nullptr, gFontTitle=nullptr, gFontNumber=nullptr, gFontSmall=nullptr;
HBRUSH gComboBrush=nullptr;
std::vector<LogEvent> gLogs;
std::vector<Alert> gAlerts;
std::vector<Host> gHosts=makeDemoHosts();
std::vector<HostEdge> gEdges=makeDemoEdges();
std::string gStatusText="Ready. Select a scenario and load the event stream.";
bool gShowingAlerts=false;
int gTableX=MAIN_X, gTableY=410, gTableW=850, gTableH=420;
int gInsightX=1130, gInsightW=270;

void setFont(HDC dc, HFONT f) { SelectObject(dc, f ? f : (HFONT)GetStockObject(DEFAULT_GUI_FONT)); }
void drawText(HDC dc, const std::string& s, RECT r, COLORREF color, HFONT font,
              UINT flags=DT_LEFT|DT_VCENTER|DT_SINGLELINE) {
    SetBkMode(dc, TRANSPARENT); SetTextColor(dc,color); setFont(dc,font);
    DrawTextA(dc,s.c_str(),(int)s.size(),&r,flags);
}
void drawRound(HDC dc, RECT r, COLORREF fill, COLORREF border, int radius=12) {
    HBRUSH b=CreateSolidBrush(fill); HPEN p=CreatePen(PS_SOLID,1,border);
    HGDIOBJ ob=SelectObject(dc,b), op=SelectObject(dc,p);
    RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);
    SelectObject(dc,ob); SelectObject(dc,op); DeleteObject(b); DeleteObject(p);
}
void fillRect(HDC dc, RECT r, COLORREF c) { HBRUSH b=CreateSolidBrush(c); FillRect(dc,&r,b); DeleteObject(b); }
void line(HDC dc,int x1,int y1,int x2,int y2,COLORREF c) {
    HPEN p=CreatePen(PS_SOLID,1,c); HGDIOBJ old=SelectObject(dc,p);
    MoveToEx(dc,x1,y1,nullptr); LineTo(dc,x2,y2); SelectObject(dc,old); DeleteObject(p);
}
std::string commaNumber(std::size_t n) {
    std::string s=std::to_string(n);
    for(int i=(int)s.size()-3;i>0;i-=3)s.insert((std::size_t)i,",");
    return s;
}
void status(const std::string& s) { gStatusText=s; if(gWindow) InvalidateRect(gWindow,nullptr,FALSE); }
void clearList() { if(gList) ListView_DeleteAllItems(gList); }
void addCell(int row,int col,const std::string& s) {
    LVITEMA item{}; item.mask=LVIF_TEXT; item.iItem=row; item.iSubItem=col;
    item.pszText=const_cast<char*>(s.c_str());
    if(col==0) ListView_InsertItem(gList,&item); else ListView_SetItem(gList,&item);
}
void showEvents() {
    clearList(); gShowingAlerts=false;
    for(size_t i=0;i<gLogs.size();++i){const auto&e=gLogs[i];int r=(int)i;
        addCell(r,0,std::to_string(e.id)); addCell(r,1,std::to_string(e.timestamp));
        addCell(r,2,std::to_string(e.sourceHost)); addCell(r,3,std::to_string(e.destinationHost));
        addCell(r,4,e.eventType); addCell(r,5,std::to_string(e.severity)); addCell(r,6,"-");
        addCell(r,7,e.message);
    }
    status("EVENT STREAM LOADED  |  "+commaNumber(gLogs.size())+" security events  |  Run threat detection to generate explainable alerts.");
}
void showAlerts() {
    clearList(); gShowingAlerts=true;
    for(size_t i=0;i<gAlerts.size();++i){const auto&a=gAlerts[i];int r=(int)i;
        addCell(r,0,std::to_string(a.id)); addCell(r,1,std::to_string(a.timestamp));
        addCell(r,2,std::to_string(a.sourceHost)); addCell(r,3,std::to_string(a.destinationHost));
        addCell(r,4,a.category); addCell(r,5,std::to_string(a.severity));
        addCell(r,6,std::to_string(a.riskScore)); addCell(r,7,a.rule+"  |  "+a.evidence);
    }
    status("ANALYSIS COMPLETE  |  "+std::to_string(gAlerts.size())+" explainable alerts  |  Risk is a rule-based priority score, not an attack probability.");
}
void loadData() {
    std::string e;
    if(loadLogsCsv("data/sample_logs.csv",gLogs,e)){
        loadHostsCsv("data/hosts.csv",gHosts,e); loadEdgesCsv("data/edges.csv",gEdges,e); showEvents(); return;
    }
    gLogs=makeDemoLogs(); showEvents();
    MessageBoxA(gWindow,("Could not load CSV; built-in demo data used.\n"+e).c_str(),"Dataset",MB_ICONWARNING);
}
void loadSelectedScenario() {
    int selected=(int)SendMessageA(gScenario,CB_GETCURSEL,0,0);
    const char* paths[]={"data/sample_logs.csv","data/scenario_normal.csv","data/scenario_shock.csv","data/stress_logs.csv"};
    const char* names[]={"Mixed demonstration","Normal operation","Capacity shock","Large-data stress"};
    if(selected<0||selected>3)selected=0;
    std::string e;
    if(!loadLogsCsv(paths[selected],gLogs,e)){
        MessageBoxA(gWindow,("Could not load scenario: "+e).c_str(),"Scenario load failed",MB_ICONERROR);return;
    }
    loadHostsCsv("data/hosts.csv",gHosts,e); loadEdgesCsv("data/edges.csv",gEdges,e);
    gAlerts.clear(); showEvents(); status(std::string("SCENARIO READY  |  ")+names[selected]+"  |  "+commaNumber(gLogs.size())+" events loaded.");
}
void runLab() {
    try {
        std::ostringstream o;
        o << "DAA ALGORITHM LAB — VERIFIED SAMPLE INSTANCES\n\n";
        o << "DIVIDE & CONQUER\n";
        o << "  Maximum subarray sum: " << daa::maximumSubarrayDivideConquer({-2,1,-3,4,-1,2,1,-5,4}).sum << "\n";
        o << "  Fast power 3^13 mod 100: " << daa::fastPower(3,13,100) << "\n";
        o << "  Celebrity index: " << daa::celebrity({{0,1,1},{0,0,0},{0,1,0}}) << "\n";
        o << "  Classical / Strassen matrices agree: " << (daa::classicalMultiply({{1,2},{3,4}},{{5,6},{7,8}})==daa::strassenMultiply({{1,2},{3,4}},{{5,6},{7,8}})?"yes":"no") << "\n\n";
        o << "GREEDY AND GRAPH ALGORITHMS\n";
        o << "  Activity selection count: " << daa::activitySelection({{1,1,3},{2,2,5},{3,4,6},{4,6,7}}).size() << "\n";
        o << "  Interval-partitioning rooms: " << daa::intervalPartitioningRooms({{1,1,4},{2,2,5},{3,5,7}}) << "\n";
        o << "  Huffman symbols encoded: " << daa::huffmanCodes({{'a',5},{'b',9},{'c',12},{'d',13}}).size() << "\n";
        std::vector<daa::WeightedEdge> graph{{0,1,1},{1,2,2},{2,3,3},{0,3,10}};
        o << "  Prim / Kruskal MST cost: " << daa::primMST(4,graph) << " / " << daa::kruskalMST(4,graph) << "\n\n";
        o << "DYNAMIC PROGRAMMING AND EXACT SEARCH\n";
        o << "  0/1 Knapsack optimum: " << daa::knapsack01({2,3,4,5},{3,4,5,8},7) << "\n";
        o << "  Matrix-chain minimum cost: " << daa::matrixChainMinimumCost({40,20,30,10,30}) << "\n";
        o << "  LCS length: " << daa::longestCommonSubsequence("AGGTAB","GXTXAYB") << "\n";
        o << "  Optimal BST cost: " << daa::optimalBSTCost({34,8,50}) << "\n";
        o << "  Bounded TSP minimum tour: " << daa::boundedTSP({{0,10,15,20},{10,0,35,25},{15,35,0,30},{20,25,30,0}}) << "\n";
        o << "  N-Queens solutions (n=4): " << daa::solveNQueens(4).size() << "\n";
        o << "  Subset sum finds 9: " << (daa::subsetSumBacktracking({3,34,4,12,5,2},9)?"yes":"no") << "\n";
        auto fifo=daa::branchAndBoundKnapsack({2,3,4,5},{3,4,5,8},7,daa::SearchOrder::FIFO);
        auto lifo=daa::branchAndBoundKnapsack({2,3,4,5},{3,4,5,8},7,daa::SearchOrder::LIFO);
        auto best=daa::branchAndBoundKnapsack({2,3,4,5},{3,4,5,8},7,daa::SearchOrder::LEAST_COST);
        o << "  B&B FIFO / LIFO / least-cost: " << fifo.bestValue << " / " << lifo.bestValue << " / " << best.bestValue << "\n";
        o << "  B&B expanded nodes: " << fifo.expandedNodes << " / " << lifo.expandedNodes << " / " << best.expandedNodes << "\n\n";
        o << "FLOW, MATCHING, NUMBER THEORY AND STRING SEARCH\n";
        o << "  Ford-Fulkerson max flow: " << daa::fordFulkersonMaxFlow({{0,3,2,0},{0,0,1,2},{0,0,0,3},{0,0,0,0}},0,3) << "\n";
        o << "  Bipartite maximum matching: " << daa::maximumBipartiteMatching({{0,1},{0},{1,2}},3) << "\n";
        o << "  CRT solution (mod 3,5,7): " << daa::chineseRemainder({2,3,2},{3,5,7}) << "\n";
        const std::string txt="ABABDABACDABABCABAB",pat="ABABCABAB";auto expected=daa::naiveMatch(txt,pat);
        o << "  Naive / RK / FA / KMP match counts: " << expected.size() << " / " << daa::rabinKarpMatch(txt,pat).size() << " / " << daa::finiteAutomatonMatch(txt,pat).size() << " / " << daa::kmpMatch(txt,pat).size() << "\n";
        o << "\nDijkstra, Bellman-Ford and Floyd-Warshall are also implemented and tested.";
        MessageBoxA(gWindow,o.str().c_str(),"DAA Algorithm Lab",MB_OK|MB_ICONINFORMATION);
    } catch(const std::exception&e) { MessageBoxA(gWindow,e.what(),"Algorithm Lab error",MB_OK|MB_ICONERROR); }
}
void showPaths() {
    try {
        auto p=shortestPathsFromHost(gHosts,gEdges,1);std::ostringstream o;
        o << "DIRECTED HOST GRAPH — DIJKSTRA FROM HOST 1\n\n";
        for(auto [id,d]:p){auto it=std::find_if(gHosts.begin(),gHosts.end(),[&](auto&h){return h.id==id;});
            o<<"Host "<<id<<"  "<<(it==gHosts.end()?"Unknown":it->name)<<" : ";
            if(d>1000000000000LL)o<<"unreachable";else o<<d<<" movement-cost units";o<<"\n";
        }
        MessageBoxA(gWindow,o.str().c_str(),"Dijkstra | Attack-path analysis",MB_OK|MB_ICONINFORMATION);
    } catch(const std::exception&e) { MessageBoxA(gWindow,e.what(),"Graph error",MB_ICONERROR); }
}
void compareMatchers() {
    std::ostringstream o;
    o << "PATTERN MATCHING STRATEGY COMPARISON\n\n";
    for(auto m:{Matcher::NAIVE,Matcher::RABIN_KARP,Matcher::FINITE_AUTOMATON,Matcher::KMP}) {
        auto r=detectThreats(gLogs,m);
        o << matcherName(m) << "\n  Alerts: " << r.alerts.size()
          << "\n  Estimated pattern checks: " << r.comparisons << "\n\n";
    }
    o << "Each matcher analyzes the same loaded event dataset.\n";
    MessageBoxA(gWindow,o.str().c_str(),"Pattern matching strategies",MB_OK|MB_ICONINFORMATION);
}
void benchmark() {
    auto rows=runBenchmarks(gLogs);std::ostringstream o;o<<std::fixed<<std::setprecision(4);
    o<<"BENCHMARKS — SAME INPUT DATASET\n\n";
    for(auto&r:rows)o<<r.operation<<" | "<<r.strategy<<" | n="<<r.inputSize<<" | "<<r.milliseconds<<" ms\nEstimated auxiliary memory: "<<r.estimatedAuxiliaryBytes<<" bytes\n"<<r.note<<"\n\n";
    std::string e;if(exportBenchmarksCsv("results/benchmark_results.csv",rows,e))o<<"CSV saved: results/benchmark_results.csv";else o<<"CSV export failed: "<<e;
    MessageBoxA(gWindow,o.str().c_str(),"Algorithm benchmarks",MB_OK|MB_ICONINFORMATION);
}
void exportData() {
    if(gAlerts.empty())gAlerts=detectThreats(gLogs).alerts;
    std::string e;
    if(exportAlertsCsv("results/security_alerts.csv",gAlerts,e))MessageBoxA(gWindow,"Exported results/security_alerts.csv","Export complete",MB_OK|MB_ICONINFORMATION);
    else MessageBoxA(gWindow,e.c_str(),"Export failed",MB_ICONERROR);
}

void drawButtonItem(const DRAWITEMSTRUCT* d) {
    RECT r=d->rcItem; int id=(int)d->CtlID; bool pressed=(d->itemState&ODS_SELECTED)!=0;
    COLORREF bg=(id==ID_DETECT)?(pressed?RGB(20,135,121):C_ACCENT):(pressed?C_PANEL3:C_PANEL2);
    COLORREF fg=(id==ID_DETECT)?RGB(7,24,31):C_TEXT;
    drawRound(d->hDC,r,bg,(id==ID_DETECT)?C_ACCENT:C_BORDER,9);
    char text[128]{};GetWindowTextA(d->hwndItem,text,sizeof(text));
    RECT tr=r;InflateRect(&tr,-7,-2);drawText(d->hDC,text,tr,fg,gFontBold,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    if(d->itemState&ODS_FOCUS){RECT fr=r;InflateRect(&fr,-4,-4);DrawFocusRect(d->hDC,&fr);}
}
void drawComboItem(const DRAWITEMSTRUCT* d) {
    if(!d->hwndItem)return;
    RECT r=d->rcItem;bool selected=(d->itemState&ODS_SELECTED)!=0;
    fillRect(d->hDC,r,selected?C_PANEL3:C_PANEL2);
    char text[128]{};
    if(d->itemID==(UINT)-1)GetWindowTextA(d->hwndItem,text,sizeof(text));
    else SendMessageA(d->hwndItem,CB_GETLBTEXT,d->itemID,(LPARAM)text);
    RECT t=r;InflateRect(&t,-10,0);drawText(d->hDC,text,t,C_TEXT,gFontBold,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
}

void drawSidebar(HDC dc,int height) {
    RECT side{0,0,SIDEBAR_W,height};fillRect(dc,side,C_SIDEBAR);
    line(dc,SIDEBAR_W-1,0,SIDEBAR_W-1,height,C_BORDER);
    RECT logo{22,26,62,66};drawRound(dc,logo,RGB(20,75,78),RGB(35,131,129),12);
    RECT letter{22,26,62,66};drawText(dc,"C",letter,C_ACCENT,gFontTitle,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawText(dc,"CYBERLOG",{72,27,198,52},C_TEXT,gFontBold);
    drawText(dc,"SECURITY ANALYTICS",{73,49,200,68},C_MUTED,gFontSmall);
    line(dc,20,88,SIDEBAR_W-20,88,C_BORDER);
    drawText(dc,"WORKSPACE",{24,111,190,132},C_MUTED,gFontSmall);
    auto nav=[&](int y,const char* glyph,const char* label,bool active){
        RECT item{14,y,SIDEBAR_W-14,y+42};if(active)drawRound(dc,item,RGB(23,55,69),RGB(27,91,101),8);
        RECT ic{25,y+9,49,y+33};drawRound(dc,ic,active?RGB(25,105,103):C_PANEL3,active?C_ACCENT:C_BORDER,6);
        drawText(dc,glyph,ic,active?C_ACCENT:C_MUTED,gFontBold,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        RECT tx{61,y+1,198,y+41};drawText(dc,label,tx,active?C_TEXT:C_MUTED,active?gFontBold:gFont,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        if(active){RECT marker{14,y+10,17,y+32};fillRect(dc,marker,C_ACCENT);}
    };
    nav(145,"O","Overview",true);nav(195,"E","Event explorer",false);nav(245,"T","Threat analytics",false);
    drawText(dc,"ALGORITHM TOOLKIT",{24,317,195,338},C_MUTED,gFontSmall);
    nav(351,"P","Pattern matching",false);nav(401,"G","Graph analysis",false);nav(451,"B","Performance lab",false);
    RECT bottom{14,height-116,SIDEBAR_W-14,height-20};drawRound(dc,bottom,RGB(17,33,51),C_BORDER,10);
    RECT dot{27,height-98,37,height-88};HBRUSH db=CreateSolidBrush(C_GREEN);FillRect(dc,&dot,db);DeleteObject(db);
    drawText(dc,"OFFLINE ENVIRONMENT",{45,height-105,SIDEBAR_W-25,height-83},C_TEXT,gFontBold);
    drawText(dc,"Local datasets only",{27,height-73,SIDEBAR_W-25,height-52},C_MUTED,gFontSmall);
    drawText(dc,"C++17  |  DAA PROJECT",{27,height-43,SIDEBAR_W-25,height-24},C_MUTED,gFontSmall);
}
void drawKpi(HDC dc,int x,int y,int w,int h,const char* label,const std::string& value,const char* note,COLORREF accent,const char* icon) {
    RECT r{x,y,x+w,y+h};drawRound(dc,r,C_PANEL,C_BORDER,12);
    RECT bar{x+1,y+14,x+4,y+h-14};fillRect(dc,bar,accent);
    RECT ic{x+w-48,y+16,x+w-20,y+44};drawRound(dc,ic,C_PANEL3,C_BORDER,7);
    drawText(dc,icon,ic,accent,gFontBold,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawText(dc,label,{x+18,y+14,x+w-58,y+35},C_MUTED,gFontSmall);
    drawText(dc,value,{x+18,y+36,x+w-20,y+76},C_TEXT,gFontNumber);
    drawText(dc,note,{x+18,y+h-26,x+w-14,y+h-8},C_MUTED,gFontSmall);
}
void drawInsights(HDC dc,int x,int y,int w,int h) {
    RECT panel{x,y,x+w,y+h};drawRound(dc,panel,C_PANEL,C_BORDER,12);
    drawText(dc,"DETECTION INTELLIGENCE",{x+18,y+16,x+w-18,y+40},C_TEXT,gFontBold);
    drawText(dc,"SIGNATURES TRIGGERED",{x+18,y+48,x+w-18,y+67},C_MUTED,gFontSmall);
    if(gAlerts.empty()){
        drawRound(dc,{x+18,y+82,x+w-18,y+151},C_PANEL2,C_BORDER,9);
        drawText(dc,"No alerts generated yet",{x+30,y+94,x+w-30,y+120},C_TEXT,gFontBold);
        drawText(dc,"Run detection to populate this panel.",{x+30,y+120,x+w-28,y+143},C_MUTED,gFontSmall);
    } else {
        std::map<std::string,int> counts;for(const auto&a:gAlerts)++counts[a.category];
        std::vector<std::pair<std::string,int>> top(counts.begin(),counts.end());
        std::sort(top.begin(),top.end(),[](const auto&a,const auto&b){return a.second>b.second;});
        int maxv=top.empty()?1:top.front().second;int cy=y+81;
        for(size_t i=0;i<top.size()&&i<3;++i){
            drawText(dc,top[i].first,{x+18,cy,x+w-60,cy+19},C_TEXT,gFontSmall);
            RECT count{x+w-51,cy-1,x+w-18,cy+19};drawText(dc,std::to_string(top[i].second),count,C_ACCENT,gFontBold,DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
            RECT track{x+18,cy+25,x+w-18,cy+31};drawRound(dc,track,C_PANEL3,C_PANEL3,5);
            RECT fill=track;fill.right=fill.left+(int)((w-36)*(double)top[i].second/maxv);if(fill.right<=fill.left)fill.right=fill.left+2;
            drawRound(dc,fill,(i==0?C_ACCENT:C_BLUE),(i==0?C_ACCENT:C_BLUE),5);
            cy+=50;
        }
    }
    line(dc,x+18,y+h-58,x+w-18,y+h-58,C_BORDER);
    drawText(dc,"MATCH ENGINE",{x+18,y+h-48,x+110,y+h-26},C_MUTED,gFontSmall);
    drawText(dc,"KMP signature scan",{x+112,y+h-48,x+w-18,y+h-26},C_TEXT,gFontSmall,DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
}
void drawNetworkCard(HDC dc,int x,int y,int w,int h) {
    RECT panel{x,y,x+w,y+h};drawRound(dc,panel,C_PANEL,C_BORDER,12);
    drawText(dc,"HOST NETWORK",{x+18,y+15,x+w-18,y+39},C_TEXT,gFontBold);
    drawText(dc,"Weighted movement graph",{x+18,y+42,x+w-18,y+62},C_MUTED,gFontSmall);
    int n=(int)gHosts.size(), e=(int)gEdges.size();
    RECT node1{x+19,y+69,x+77,y+117};drawRound(dc,node1,C_PANEL3,C_BLUE,9);
    drawText(dc,std::to_string(n),node1,C_TEXT,gFontNumber,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawText(dc,"HOSTS",{x+88,y+72,x+w-16,y+92},C_MUTED,gFontSmall);
    drawText(dc,"Monitored endpoints",{x+88,y+92,x+w-16,y+113},C_TEXT,gFontBold);
    line(dc,x+18,y+128,x+w-18,y+128,C_BORDER);
    drawText(dc,"NETWORK EDGES",{x+18,y+139,x+130,y+160},C_MUTED,gFontSmall);
    drawText(dc,std::to_string(e),{x+w-64,y+135,x+w-18,y+165},C_TEXT,gFontNumber,DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
    drawText(dc,"Dijkstra computes minimum-cost host routes.",{x+18,y+h-22,x+w-18,y+h-6},C_MUTED,gFontSmall);
}
void updateLayout(int width,int height) {
    int mainW=width-MAIN_X-RIGHT_MARGIN;if(mainW<720)mainW=720;
    int x=MAIN_X+80,y=116;int h=40;
    MoveWindow(gScenario,x,y,184,h+120,TRUE);x+=194;
    const int ids[]={ID_LOAD,ID_DETECT,ID_SORT,ID_PATH,ID_BENCH,ID_EXPORT,ID_LAB};
    const int widths[]={76,128,112,112,108,100,126};
    for(int i=0;i<7;++i){MoveWindow(gButtons[i],x,y,widths[i],h,TRUE);x+=widths[i]+8;}
    int sideW=266;int gap=16;int tableW=mainW-sideW-gap;if(tableW<600)tableW=600;
    int tableTop=334;gTableX=MAIN_X;gTableY=424;gTableW=tableW;gTableH=height-gTableY-28;
    gInsightX=MAIN_X+tableW+gap;gInsightW=sideW;
    if(gList){MoveWindow(gList,gTableX+1,gTableY,gTableW-2,gTableH,TRUE);
        int col[]={58,116,58,58,172,66,68};
        int used=0;for(int i=0;i<7;++i){ListView_SetColumnWidth(gList,i,col[i]);used+=col[i];}
        ListView_SetColumnWidth(gList,7,std::max(170,gTableW-used-6));
    }
    (void)tableTop;
}
void paintDashboard(HDC dc,int width,int height) {
    RECT all{0,0,width,height};fillRect(dc,all,C_BG);drawSidebar(dc,height);
    // Top heading and environment indicator.
    drawText(dc,"SECURITY OPERATIONS CENTER",{MAIN_X,25,width-300,62},C_TEXT,gFontTitle);
    drawText(dc,"Threat monitoring, event correlation and algorithmic analysis",{MAIN_X+1,65,width-260,88},C_MUTED,gFont);
    RECT pill{width-220,31,width-26,63};drawRound(dc,pill,RGB(17,53,51),RGB(32,100,91),16);
    RECT pd{width-202,43,width-192,53};HBRUSH pb=CreateSolidBrush(C_GREEN);FillRect(dc,&pd,pb);DeleteObject(pb);
    drawText(dc,"OFFLINE SIMULATION",{width-183,33,width-37,61},C_GREEN,gFontBold,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    drawText(dc,"SCENARIO",{MAIN_X,123,MAIN_X+72,146},C_MUTED,gFontSmall);
    // Status strip.
    RECT sr{MAIN_X,166,width-RIGHT_MARGIN,194};
    COLORREF statusAccent=gAlerts.empty()?C_BLUE:C_ACCENT;
    drawRound(dc,sr,C_PANEL,C_BORDER,8);RECT accent{MAIN_X+1,172,MAIN_X+4,188};fillRect(dc,accent,statusAccent);
    std::string stat=gStatusText;if(stat.size()>140)stat=stat.substr(0,137)+"...";
    drawText(dc,stat,{MAIN_X+14,168,width-RIGHT_MARGIN-12,192},C_TEXT,gFontSmall);
    // KPI cards.
    int mainW=width-MAIN_X-RIGHT_MARGIN;int gap=14;int kw=(mainW-gap*3)/4;int ky=210,kh=100;
    int critical=0,high=0;for(const auto&a:gAlerts){if(a.severity>=4)++critical;if(a.riskScore>=70)++high;}
    int x=MAIN_X;
    drawKpi(dc,x,ky,kw,kh,"SECURITY EVENTS",commaNumber(gLogs.size()),"Loaded from local CSV dataset",C_BLUE,"EV");x+=kw+gap;
    drawKpi(dc,x,ky,kw,kh,"GENERATED ALERTS",commaNumber(gAlerts.size()),gAlerts.empty()?"No active detections":"Explainable rule matches",C_ACCENT,"AL");x+=kw+gap;
    drawKpi(dc,x,ky,kw,kh,"HIGH SEVERITY",commaNumber((size_t)critical),"Severity level 4 or 5",C_RED,"HI");x+=kw+gap;
    drawKpi(dc,x,ky,kw,kh,"HIGH PRIORITY",commaNumber((size_t)high),"Risk score 70 or above",C_AMBER,"RK");
    // Event stream card and right insight cards.
    int sideW=266;int tableW=mainW-sideW-16;int top=334;
    drawText(dc,gShowingAlerts?"DETECTION RESULTS":"SECURITY EVENT STREAM",{MAIN_X,top,MAIN_X+430,top+25},C_TEXT,gFontBold);
    drawText(dc,gShowingAlerts?"Prioritized findings with rule evidence":"Incoming telemetry and event records",{MAIN_X,top+25,MAIN_X+500,top+46},C_MUTED,gFontSmall);
    RECT countPill{MAIN_X+tableW-102,top+6,MAIN_X+tableW-8,top+31};drawRound(dc,countPill,C_PANEL2,C_BORDER,10);
    drawText(dc,commaNumber(gShowingAlerts?gAlerts.size():gLogs.size())+(gShowingAlerts?" ALERTS":" EVENTS"),countPill,C_ACCENT,gFontBold,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    RECT tablePanel{MAIN_X,top+53,MAIN_X+tableW, height-18};drawRound(dc,tablePanel,C_PANEL,C_BORDER,10);
    RECT head{MAIN_X+1,top+54,MAIN_X+tableW-1,top+88};fillRect(dc,head,C_PANEL3);
    const char* heads[]={"ID","TIMESTAMP","SOURCE","TARGET","EVENT / ALERT","SEV","RISK","MESSAGE / EVIDENCE"};
    int cw[]={58,116,58,58,172,66,68};int cx=MAIN_X+12;
    for(int i=0;i<8;++i){int ww=(i<7?cw[i]:tableW-std::accumulate(cw,cw+7,0)-28);RECT tr{cx,top+56,cx+ww,top+85};drawText(dc,heads[i],tr,C_MUTED,gFontSmall,DT_LEFT|DT_VCENTER|DT_SINGLELINE);cx+=ww;}
    drawInsights(dc,gInsightX,top,sideW,300);
    drawNetworkCard(dc,gInsightX,top+316,sideW,std::max(190,std::min(210,height-(top+316)-22)));
    // Bottom footnote and version.
    drawText(dc,"CYBERLOG  |  DAA PROJECT  |  Simulated telemetry; not connected to a live network",{MAIN_X,height-17,width-270,height-2},C_MUTED,gFontSmall);
    drawText(dc,"BUILD 01.0",{width-110,height-17,width-24,height-2},C_MUTED,gFontSmall,DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
}

LRESULT CALLBACK wndProc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg) {
    case WM_CREATE: {
        gWindow=w;
        gFont=CreateFontA(-13,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,"Segoe UI");
        gFontBold=CreateFontA(-13,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,"Segoe UI");
        gFontTitle=CreateFontA(-27,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,"Segoe UI");
        gFontNumber=CreateFontA(-27,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,"Segoe UI");
        gFontSmall=CreateFontA(-11,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,"Segoe UI");
        gComboBrush=CreateSolidBrush(C_PANEL2);
        INITCOMMONCONTROLSEX ic{sizeof(ic),ICC_LISTVIEW_CLASSES};InitCommonControlsEx(&ic);
        gScenario=CreateWindowExA(0,"COMBOBOX","",WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST|CBS_OWNERDRAWFIXED|CBS_HASSTRINGS,0,0,184,150,w,(HMENU)ID_SCENARIO,GetModuleHandleA(nullptr),nullptr);
        SendMessageA(gScenario,CB_ADDSTRING,0,(LPARAM)"Mixed demonstration");
        SendMessageA(gScenario,CB_ADDSTRING,0,(LPARAM)"Normal operation");
        SendMessageA(gScenario,CB_ADDSTRING,0,(LPARAM)"Capacity shock");
        SendMessageA(gScenario,CB_ADDSTRING,0,(LPARAM)"Large-data stress");
        SendMessageA(gScenario,CB_SETCURSEL,0,0);SendMessageA(gScenario,WM_SETFONT,(WPARAM)gFontBold,TRUE);
        const char* labels[]={"Load data","Detect threats","Sort by risk","Dijkstra paths","Benchmarks","Export CSV","DAA Algorithm Lab"};
        const int ids[]={ID_LOAD,ID_DETECT,ID_SORT,ID_PATH,ID_BENCH,ID_EXPORT,ID_LAB};
        for(int i=0;i<7;++i){gButtons[i]=CreateWindowExA(0,"BUTTON",labels[i],WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,0,0,80,40,w,(HMENU)(INT_PTR)ids[i],GetModuleHandleA(nullptr),nullptr);}
        gList=CreateWindowExA(0,WC_LISTVIEWA,"",WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER|LVS_SINGLESEL|LVS_SHOWSELALWAYS,0,0,100,100,w,(HMENU)2001,GetModuleHandleA(nullptr),nullptr);
        ListView_SetExtendedListViewStyle(gList,LVS_EX_FULLROWSELECT|LVS_EX_DOUBLEBUFFER|LVS_EX_INFOTIP);
        ListView_SetBkColor(gList,C_PANEL);ListView_SetTextBkColor(gList,C_PANEL);ListView_SetTextColor(gList,C_TEXT);SendMessageA(gList,WM_SETFONT,(WPARAM)gFont,TRUE);
        const char* heads[]={"ID","Timestamp","Source","Target","Event / Alert","Severity","Risk","Message / Evidence"};
        int widths[]={58,116,58,58,172,66,68,320};
        for(int i=0;i<8;++i){LVCOLUMNA c{};c.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_SUBITEM;c.pszText=(LPSTR)heads[i];c.cx=widths[i];c.iSubItem=i;ListView_InsertColumn(gList,i,&c);}
        updateLayout(1500,900);loadData();return 0;
    }
    case WM_ERASEBKGND:return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);RECT r{};GetClientRect(w,&r);
        HDC mem=CreateCompatibleDC(dc);HBITMAP bmp=CreateCompatibleBitmap(dc,r.right,r.bottom);HGDIOBJ old=SelectObject(mem,bmp);
        paintDashboard(mem,r.right,r.bottom);BitBlt(dc,0,0,r.right,r.bottom,mem,0,0,SRCCOPY);
        SelectObject(mem,old);DeleteObject(bmp);DeleteDC(mem);EndPaint(w,&ps);return 0;
    }
    case WM_SIZE:{updateLayout(LOWORD(lp),HIWORD(lp));InvalidateRect(w,nullptr,TRUE);return 0;}
    case WM_GETMINMAXINFO:{auto*m=(MINMAXINFO*)lp;m->ptMinTrackSize.x=1260;m->ptMinTrackSize.y=760;return 0;}
    case WM_MEASUREITEM:{auto*m=(MEASUREITEMSTRUCT*)lp;if(m->CtlType==ODT_COMBOBOX){m->itemHeight=30;return TRUE;}break;}
    case WM_DRAWITEM:{auto*d=(DRAWITEMSTRUCT*)lp;if(d->CtlType==ODT_BUTTON){drawButtonItem(d);return TRUE;}if(d->CtlType==ODT_COMBOBOX){drawComboItem(d);return TRUE;}break;}
    case WM_CTLCOLORLISTBOX:{HDC dc=(HDC)wp;SetTextColor(dc,C_TEXT);SetBkColor(dc,C_PANEL2);return (LRESULT)gComboBrush;}
    case WM_NOTIFY:{auto*hdr=(NMHDR*)lp;if(hdr->hwndFrom==gList&&hdr->code==NM_CUSTOMDRAW){auto*cd=(NMLVCUSTOMDRAW*)lp;
        if(cd->nmcd.dwDrawStage==CDDS_PREPAINT)return CDRF_NOTIFYITEMDRAW;
        if(cd->nmcd.dwDrawStage==CDDS_ITEMPREPAINT){bool selected=(cd->nmcd.uItemState&CDIS_SELECTED)!=0;cd->clrTextBk=selected?RGB(29,65,79):(((int)cd->nmcd.dwItemSpec%2)?C_PANEL:C_PANEL2);cd->clrText=C_TEXT;return CDRF_NOTIFYSUBITEMDRAW;}
        if(cd->nmcd.dwDrawStage==(CDDS_ITEMPREPAINT|CDDS_SUBITEM)){int col=cd->iSubItem;cd->clrText=C_TEXT;
            if(gShowingAlerts&&(col==5||col==6)){
                char value[32]{};
                LVITEMA item{};
                item.iSubItem = col;
                item.cchTextMax = static_cast<int>(sizeof(value));
                item.pszText = value;
                SendMessageA(gList, LVM_GETITEMTEXTA,
                             static_cast<WPARAM>(cd->nmcd.dwItemSpec),
                             reinterpret_cast<LPARAM>(&item));
                const int n = std::atoi(value);
                if(col==5) cd->clrText=(n>=5?C_RED:(n>=3?C_AMBER:C_GREEN));
                else cd->clrText=(n>=70?C_RED:(n>=40?C_AMBER:C_ACCENT));
            }
            else if(col==0)cd->clrText=C_BLUE;
            return CDRF_NEWFONT;
        }
        return CDRF_DODEFAULT;
    }break;}
    case WM_LBUTTONDOWN:{
        int mx=(int)(short)LOWORD(lp), my=(int)(short)HIWORD(lp);
        if(mx<SIDEBAR_W){
            if(my>=195&&my<237){showEvents();InvalidateRect(w,nullptr,FALSE);return 0;}
            if(my>=245&&my<287){auto r=detectThreats(gLogs,Matcher::KMP);gAlerts=std::move(r.alerts);showAlerts();InvalidateRect(w,nullptr,FALSE);return 0;}
            if(my>=351&&my<393){compareMatchers();return 0;}
            if(my>=401&&my<443){showPaths();return 0;}
            if(my>=451&&my<493){benchmark();return 0;}
        }
        break;
    }
    case WM_COMMAND:switch(LOWORD(wp)){
        case ID_LOAD:loadSelectedScenario();InvalidateRect(w,nullptr,FALSE);break;
        case ID_DETECT:{auto r=detectThreats(gLogs,Matcher::KMP);gAlerts=std::move(r.alerts);showAlerts();InvalidateRect(w,nullptr,FALSE);break;}
        case ID_SORT:if(gAlerts.empty())gAlerts=detectThreats(gLogs).alerts;sortAlertsByRisk(gAlerts,true);showAlerts();status("ALERTS SORTED  |  Highest rule-based risk score first.");InvalidateRect(w,nullptr,FALSE);break;
        case ID_PATH:showPaths();break;
        case ID_BENCH:benchmark();break;
        case ID_EXPORT:exportData();break;
        case ID_LAB:runLab();break;
    }return 0;
    case WM_DESTROY:
        if(gFont)DeleteObject(gFont);if(gFontBold)DeleteObject(gFontBold);if(gFontTitle)DeleteObject(gFontTitle);if(gFontNumber)DeleteObject(gFontNumber);if(gFontSmall)DeleteObject(gFontSmall);if(gComboBrush)DeleteObject(gComboBrush);
        PostQuitMessage(0);return 0;
    }
    return DefWindowProcA(w,msg,wp,lp);
}
}
int WINAPI WinMain(HINSTANCE h,HINSTANCE,LPSTR,int show) {
    WNDCLASSA wc{};wc.lpfnWndProc=wndProc;wc.hInstance=h;wc.lpszClassName="CyberLogThreatEngineWindow";
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=CreateSolidBrush(C_BG);wc.hIcon=LoadIcon(nullptr,IDI_SHIELD);
    if(!wc.hIcon)wc.hIcon=LoadIcon(nullptr,IDI_APPLICATION);
    if(!RegisterClassA(&wc))return 1;
    HWND w=CreateWindowExA(WS_EX_APPWINDOW,wc.lpszClassName,"CyberLog | Security Operations Center",WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,CW_USEDEFAULT,1500,930,nullptr,nullptr,h,nullptr);
    if(!w)return 1;ShowWindow(w,show);UpdateWindow(w);
    MSG m;while(GetMessageA(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessageA(&m);}return (int)m.wParam;
}
#endif
