#include "algorithms.hpp"
#include <cmath>
#include <climits>
#include <deque>
#include <numeric>
#include <set>
#include <stdexcept>

namespace daa {
namespace {
void mergeRange(std::vector<int>& a, std::vector<int>& tmp, int l, int m, int r) {
    int i=l, j=m+1, k=l;
    while (i<=m && j<=r) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i<=m) tmp[k++] = a[i++];
    while (j<=r) tmp[k++] = a[j++];
    for (int p=l; p<=r; ++p) a[p]=tmp[p];
}
void mergeRec(std::vector<int>& a, std::vector<int>& tmp, int l, int r) {
    if (l>=r) return;
    int m=l+(r-l)/2;
    mergeRec(a,tmp,l,m); mergeRec(a,tmp,m+1,r); mergeRange(a,tmp,l,m,r);
}
int partition(std::vector<int>& a, int low, int high) {
    // Median-of-three pivot reduces the chance of quadratic behaviour on already sorted input.
    int mid = low + (high - low) / 2;
    if (a[mid] < a[low]) std::swap(a[mid], a[low]);
    if (a[high] < a[low]) std::swap(a[high], a[low]);
    if (a[high] < a[mid]) std::swap(a[high], a[mid]);
    int pivot = a[mid];
    std::swap(a[mid], a[high]);
    int i = low - 1;
    for (int j = low; j < high; ++j) if (a[j] <= pivot) std::swap(a[++i], a[j]);
    std::swap(a[i + 1], a[high]);
    return i + 1;
}
long long addMod(long long a,long long b,long long mod) {
    return a >= mod - b ? a - (mod - b) : a + b;
}
long long modMul(long long a,long long b,long long mod) {
    if (mod == 1) return 0;
    a %= mod; if (a < 0) a += mod;
    b %= mod; if (b < 0) b += mod;
    long long result = 0;
    while (b > 0) {
        if (b & 1LL) result = addMod(result, a, mod);
        b >>= 1LL;
        if (b) a = addMod(a, a, mod);
    }
    return result;
}
Matrix addMatrix(const Matrix& a,const Matrix& b,int sign=1) {
    int n=(int)a.size(); Matrix c(n,std::vector<long long>(n));
    for(int i=0;i<n;++i) { for(int j=0;j<n;++j) c[i][j]=a[i][j]+sign*b[i][j]; }
    return c;
}
Matrix strassenSquare(const Matrix& a,const Matrix& b) {
    int n=(int)a.size();
    if(n<=32) return classicalMultiply(a,b);
    int h=n/2;
    auto part=[&](int r,int c){ Matrix x(h,std::vector<long long>(h)); for(int i=0;i<h;++i) for(int j=0;j<h;++j)x[i][j]=a[i+r][j+c]; return x; };
    Matrix a11=part(0,0),a12=part(0,h),a21=part(h,0),a22=part(h,h);
    auto bpart=[&](int r,int c){ Matrix x(h,std::vector<long long>(h)); for(int i=0;i<h;++i) for(int j=0;j<h;++j)x[i][j]=b[i+r][j+c]; return x; };
    Matrix b11=bpart(0,0),b12=bpart(0,h),b21=bpart(h,0),b22=bpart(h,h);
    Matrix m1=strassenSquare(addMatrix(a11,a22),addMatrix(b11,b22));
    Matrix m2=strassenSquare(addMatrix(a21,a22),b11);
    Matrix m3=strassenSquare(a11,addMatrix(b12,b22,-1));
    Matrix m4=strassenSquare(a22,addMatrix(b21,b11,-1));
    Matrix m5=strassenSquare(addMatrix(a11,a12),b22);
    Matrix m6=strassenSquare(addMatrix(a21,a11,-1),addMatrix(b11,b12));
    Matrix m7=strassenSquare(addMatrix(a12,a22,-1),addMatrix(b21,b22));
    Matrix c(n,std::vector<long long>(n));
    Matrix c11=addMatrix(addMatrix(addMatrix(m1,m4),m5,-1),m7);
    Matrix c12=addMatrix(m3,m5), c21=addMatrix(m2,m4);
    Matrix c22=addMatrix(addMatrix(addMatrix(m1,m2,-1),m3),m6);
    for(int i=0;i<h;++i) for(int j=0;j<h;++j){ c[i][j]=c11[i][j]; c[i][j+h]=c12[i][j]; c[i+h][j]=c21[i][j]; c[i+h][j+h]=c22[i][j]; }
    return c;
}
long long extendedGcd(long long a,long long b,long long& x,long long& y){
    if(!b){x=1;y=0;return a;} long long x1,y1,g=extendedGcd(b,a%b,x1,y1); x=y1; y=x1-(a/b)*y1; return g;
}
struct BBItem{int w,v,original; double ratio;};
struct BBNode{int level,weight,value; double bound; std::vector<int> chosen;};
double fractionalBound(const BBNode& node,const std::vector<BBItem>& items,int cap){
    if(node.weight>=cap) return node.value;
    double bound=node.value; int w=node.weight;
    for(int i=node.level+1;i<(int)items.size();++i){
        if(w+items[i].w<=cap){w+=items[i].w;bound+=items[i].v;}
        else {bound+=(cap-w)*items[i].ratio;break;}
    }
    return bound;
}
}

void mergeSort(std::vector<int>& a){ if(a.size()<2)return; std::vector<int> tmp(a.size()); mergeRec(a,tmp,0,(int)a.size()-1); }
void quickSort(std::vector<int>& a,int low,int high){ if(low<high){int p=partition(a,low,high); if(p>low)quickSort(a,low,p-1); if(p<high)quickSort(a,p+1,high);} }
int binarySearchIterative(const std::vector<int>& a,int key){int l=0,r=(int)a.size()-1;while(l<=r){int m=l+(r-l)/2;if(a[m]==key)return m;if(a[m]<key)l=m+1;else r=m-1;}return -1;}
int binarySearchRecursive(const std::vector<int>& a,int key,int low,int high){if(low>high)return -1;int m=low+(high-low)/2;if(a[m]==key)return m;return a[m]<key?binarySearchRecursive(a,key,m+1,high):binarySearchRecursive(a,key,low,m-1);}
SubarrayResult maximumSubarrayDivideConquer(const std::vector<int>& a){
    if(a.empty())throw std::invalid_argument("maximum subarray needs non-empty input");
    std::function<SubarrayResult(int,int)> rec=[&](int l,int r)->SubarrayResult{
        if(l==r) return {a[l],l,r};
        int m=(l+r)/2; auto x=rec(l,m),y=rec(m+1,r);
        long long s=0,bestL=std::numeric_limits<long long>::lowest();int li=m;
        for(int i=m;i>=l;--i){s+=a[i];if(s>bestL){bestL=s;li=i;}}
        s=0;long long bestR=std::numeric_limits<long long>::lowest();int ri=m+1;
        for(int i=m+1;i<=r;++i){s+=a[i];if(s>bestR){bestR=s;ri=i;}}
        SubarrayResult z{bestL+bestR,li,ri}; return x.sum>=y.sum&&x.sum>=z.sum?x:(y.sum>=z.sum?y:z);
    }; return rec(0,(int)a.size()-1);
}
long long fastPower(long long base,unsigned long long e,long long mod){
    if(mod<0) throw std::invalid_argument("modulus cannot be negative");
    if(mod==1) return 0;
    long long result=1; if(mod)base=((base%mod)+mod)%mod;
    while(e){if(e&1)result=mod?modMul(result,base,mod):result*base;e>>=1;if(e)base=mod?modMul(base,base,mod):base*base;}return result;
}
int celebrity(const std::vector<std::vector<int>>& k){
    int n=(int)k.size();if(!n)return -1;for(auto&r:k)if((int)r.size()!=n)throw std::invalid_argument("celebrity matrix must be square");
    int a=0,b=n-1;while(a<b){if(k[a][b])++a;else --b;}for(int i=0;i<n;++i)if(i!=a&&(k[a][i]||!k[i][a]))return -1;return a;
}
Matrix classicalMultiply(const Matrix&a,const Matrix&b){
    int n=(int)a.size();if(!n||b.size()!=a.size())throw std::invalid_argument("matrices must be non-empty and square");
    for(auto&r:a) if((int)r.size()!=n) throw std::invalid_argument("matrix A not square");
    for(auto&r:b) if((int)r.size()!=n) throw std::invalid_argument("matrix B not square");
    Matrix c(n,std::vector<long long>(n));for(int i=0;i<n;++i)for(int k=0;k<n;++k)for(int j=0;j<n;++j)c[i][j]+=a[i][k]*b[k][j];return c;
}
Matrix strassenMultiply(const Matrix&a,const Matrix&b){
    int n=(int)a.size();if(!n||b.size()!=a.size())throw std::invalid_argument("matrices must be non-empty and square");
    int p=1;while(p<n)p*=2;Matrix x(p,std::vector<long long>(p)),y=x;
    for(int i=0;i<n;++i){if((int)a[i].size()!=n||(int)b[i].size()!=n)throw std::invalid_argument("matrices must be square");for(int j=0;j<n;++j){x[i][j]=a[i][j];y[i][j]=b[i][j];}}
    Matrix z=strassenSquare(x,y),out(n,std::vector<long long>(n));for(int i=0;i<n;++i)for(int j=0;j<n;++j)out[i][j]=z[i][j];return out;
}
std::vector<Interval> activitySelection(std::vector<Interval> v){std::sort(v.begin(),v.end(),[](auto&a,auto&b){return a.finish==b.finish?a.start<b.start:a.finish<b.finish;});std::vector<Interval> out;int last=std::numeric_limits<int>::min();for(auto&x:v)if(x.start>=last){out.push_back(x);last=x.finish;}return out;}
int intervalPartitioningRooms(std::vector<Interval> v){std::sort(v.begin(),v.end(),[](auto&a,auto&b){return a.start<b.start;});std::priority_queue<int,std::vector<int>,std::greater<int>> q;for(auto&x:v){if(!q.empty()&&q.top()<=x.start)q.pop();q.push(x.finish);}return (int)q.size();}
std::map<char,std::string> huffmanCodes(const std::map<char,int>& f){
    struct N{int freq;char ch;int left,right;};std::vector<N> nodes;
    using P=std::pair<int,int>;std::priority_queue<P,std::vector<P>,std::greater<P>> q;
    for(auto [c,w]:f){if(w<0)throw std::invalid_argument("negative frequency");nodes.push_back({w,c,-1,-1});q.push({w,(int)nodes.size()-1});}
    std::map<char,std::string> result;if(q.empty())return result;if(q.size()==1){result[nodes[q.top().second].ch]="0";return result;}
    while(q.size()>1){auto [wa,a]=q.top();q.pop();auto [wb,b]=q.top();q.pop();nodes.push_back({wa+wb,0,a,b});q.push({wa+wb,(int)nodes.size()-1});}
    std::function<void(int,std::string)> walk=[&](int i,std::string s){if(nodes[i].left<0){result[nodes[i].ch]=s;return;}walk(nodes[i].left,s+"0");walk(nodes[i].right,s+"1");};walk(q.top().second,"");return result;
}
PathResult dijkstra(int n,const std::vector<WeightedEdge>&e,int s){
    if(n<=0||s<0||s>=n) throw std::invalid_argument("invalid graph/source");
    std::vector<std::vector<std::pair<int,int>>>g(n);
    for(auto x:e){if(x.u<0||x.v<0||x.u>=n||x.v>=n||x.weight<0)throw std::invalid_argument("Dijkstra requires valid vertices and non-negative weights");g[x.u].push_back({x.v,x.weight});}
    const long long INF=std::numeric_limits<long long>::max()/4;PathResult r{std::vector<long long>(n,INF),std::vector<int>(n,-1)};using Q=std::pair<long long,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>q;r.distance[s]=0;q.push({0,s});
    while(!q.empty()){auto [d,u]=q.top();q.pop();if(d!=r.distance[u])continue;for(auto [v,w]:g[u])if(d+w<r.distance[v]){r.distance[v]=d+w;r.parent[v]=u;q.push({d+w,v});}}return r;
}
long long primMST(int n,const std::vector<WeightedEdge>&e){if(n<=0)return 0;std::vector<std::vector<std::pair<int,int>>>g(n);for(auto x:e){g[x.u].push_back({x.v,x.weight});g[x.v].push_back({x.u,x.weight});}std::vector<int>used(n);std::priority_queue<std::pair<int,int>,std::vector<std::pair<int,int>>,std::greater<std::pair<int,int>>>q;q.push({0,0});long long total=0;int count=0;while(!q.empty()){auto [w,u]=q.top();q.pop();if(used[u])continue;used[u]=1;total+=w;++count;for(auto [v,c]:g[u])if(!used[v])q.push({c,v});}if(count!=n)throw std::runtime_error("graph is disconnected");return total;}
long long kruskalMST(int n,std::vector<WeightedEdge>e){std::sort(e.begin(),e.end(),[](auto&a,auto&b){return a.weight<b.weight;});std::vector<int>p(n),rank(n);std::iota(p.begin(),p.end(),0);std::function<int(int)>find=[&](int x){return p[x]==x?x:p[x]=find(p[x]);};long long sum=0;int used=0;for(auto x:e){int a=find(x.u),b=find(x.v);if(a!=b){if(rank[a]<rank[b])std::swap(a,b);p[b]=a;if(rank[a]==rank[b])rank[a]++;sum+=x.weight;if(++used==n-1)break;}}if(n>0&&used!=n-1)throw std::runtime_error("graph is disconnected");return sum;}
std::vector<long long> bellmanFord(int n,const std::vector<WeightedEdge>&e,int s,bool&neg){const long long I=std::numeric_limits<long long>::max()/4;std::vector<long long>d(n,I);d[s]=0;for(int i=1;i<n;++i){bool change=false;for(auto x:e)if(d[x.u]!=I&&d[x.u]+x.weight<d[x.v]){d[x.v]=d[x.u]+x.weight;change=true;}if(!change)break;}neg=false;for(auto x:e)if(d[x.u]!=I&&d[x.u]+x.weight<d[x.v])neg=true;return d;}
Matrix floydWarshall(Matrix d){int n=(int)d.size();for(auto&r:d)if((int)r.size()!=n)throw std::invalid_argument("distance matrix must be square");const long long I=std::numeric_limits<long long>::max()/4;for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][k]<I&&d[k][j]<I&&d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];return d;}
int knapsack01(const std::vector<int>&w,const std::vector<int>&v,int cap){if(w.size()!=v.size()||cap<0)throw std::invalid_argument("invalid knapsack input");std::vector<int>dp(cap+1);for(size_t i=0;i<w.size();++i){if(w[i]<0)throw std::invalid_argument("negative weight");for(int c=cap;c>=w[i];--c)dp[c]=std::max(dp[c],dp[c-w[i]]+v[i]);}return dp[cap];}
long long matrixChainMinimumCost(const std::vector<int>&p){int n=(int)p.size()-1;if(n<=0)return 0;std::vector<std::vector<long long>>d(n,std::vector<long long>(n));for(int len=2;len<=n;++len)for(int i=0;i+len<=n;++i){int j=i+len-1;d[i][j]=std::numeric_limits<long long>::max();for(int k=i;k<j;++k)d[i][j]=std::min(d[i][j],d[i][k]+d[k+1][j]+1LL*p[i]*p[k+1]*p[j+1]);}return d[0][n-1];}
int longestCommonSubsequence(const std::string&a,const std::string&b){std::vector<int>p(b.size()+1),c(b.size()+1);for(char x:a){for(size_t j=1;j<=b.size();++j)c[j]=x==b[j-1]?p[j-1]+1:std::max(p[j],c[j-1]);std::swap(p,c);std::fill(c.begin(),c.end(),0);}return p.back();}
long long optimalBSTCost(const std::vector<int>&f){int n=(int)f.size();std::vector<std::vector<long long>>d(n,std::vector<long long>(n));std::vector<long long>prefix(n+1);for(int i=0;i<n;++i){if(f[i]<0)throw std::invalid_argument("negative frequency");prefix[i+1]=prefix[i]+f[i];d[i][i]=f[i];}for(int len=2;len<=n;++len)for(int i=0;i+len<=n;++i){int j=i+len-1;d[i][j]=std::numeric_limits<long long>::max();long long sum=prefix[j+1]-prefix[i];for(int r=i;r<=j;++r)d[i][j]=std::min(d[i][j],sum+(r>i?d[i][r-1]:0)+(r<j?d[r+1][j]:0));}return n?d[0][n-1]:0;}
long long boundedTSP(const Matrix&c,int start){int n=(int)c.size();if(n==0)return 0;if(n>15)throw std::invalid_argument("bounded TSP supports at most 15 vertices");if(start<0||start>=n)throw std::invalid_argument("invalid TSP start");for(auto&r:c)if((int)r.size()!=n)throw std::invalid_argument("cost matrix must be square");if(n==1)return 0;const long long I=std::numeric_limits<long long>::max()/4;int all=(1<<n)-1;std::vector<std::vector<long long>>dp(1<<n,std::vector<long long>(n,I));dp[1<<start][start]=0;for(int mask=0;mask<=all;++mask)if(mask&(1<<start))for(int u=0;u<n;++u)if(dp[mask][u]<I)for(int v=0;v<n;++v)if(!(mask&(1<<v)))dp[mask|1<<v][v]=std::min(dp[mask|1<<v][v],dp[mask][u]+c[u][v]);long long ans=I;for(int u=0;u<n;++u)if(u!=start)ans=std::min(ans,dp[all][u]+c[u][start]);return ans;}
std::vector<std::vector<int>> solveNQueens(int n){if(n<1||n>14)throw std::invalid_argument("N-Queens supports n from 1 to 14");std::vector<std::vector<int>>out;std::vector<int>pos(n);std::function<void(int,int,int,int)>go=[&](int r,int col,int d1,int d2){if(r==n){out.push_back(pos);return;}for(int c=0;c<n;++c)if(!(col>>c&1)&&!(d1>>(r-c+n-1)&1)&&!(d2>>(r+c)&1)){pos[r]=c;go(r+1,col|1<<c,d1|1<<(r-c+n-1),d2|1<<(r+c));}};go(0,0,0,0);return out;}
bool subsetSum(const std::vector<int>&a,int target){if(target<0)return false;std::vector<char>d(target+1);d[0]=1;for(int x:a){if(x<0)throw std::invalid_argument("subset sum implementation expects non-negative values");for(int s=target;s>=x;--s)if(d[s-x])d[s]=1;}return d[target];}
bool subsetSumBacktracking(const std::vector<int>&a,int target){
    if(target<0) return false;
    for(int x:a) if(x<0) throw std::invalid_argument("subset sum backtracking expects non-negative values");
    std::vector<int> suffix(a.size()+1);
    for(int i=(int)a.size()-1;i>=0;--i) suffix[i]=suffix[i+1]+a[i];
    std::function<bool(size_t,int)> search=[&](size_t i,int remaining){
        if(remaining==0) return true;
        if(i==a.size()||remaining<0||suffix[i]<remaining) return false;
        return search(i+1,remaining-a[i])||search(i+1,remaining);
    };
    return search(0,target);
}
BranchBoundResult branchAndBoundKnapsack(const std::vector<int>&w,const std::vector<int>&v,int cap,SearchOrder order){
    if(w.size()!=v.size()||cap<0) throw std::invalid_argument("invalid branch-and-bound input");
    std::vector<BBItem>items;
    for(size_t i=0;i<w.size();++i){if(w[i]<=0||v[i]<0)throw std::invalid_argument("weights must be positive and values non-negative");items.push_back({w[i],v[i],(int)i,(double)v[i]/w[i]});}
    std::sort(items.begin(),items.end(),[](auto&a,auto&b){return a.ratio>b.ratio;});
    BBNode root{-1,0,0,0,{}};root.bound=fractionalBound(root,items,cap);std::deque<BBNode>dq;dq.push_back(root);std::vector<BBNode>heapStore;std::priority_queue<std::pair<double,int>,std::vector<std::pair<double,int>>,std::greater<std::pair<double,int>>>pq;heapStore.push_back(root);if(order==SearchOrder::LEAST_COST){pq.push({-root.bound,0});dq.clear();}
    int best=0;std::vector<int>bestPick;std::uint64_t expanded=0;
    auto process=[&](BBNode node,auto&&push){++expanded;if(node.level==(int)items.size()-1)return;int k=node.level+1;
      BBNode take=node;take.level=k;take.weight+=items[k].w;take.value+=items[k].v;take.chosen.push_back(items[k].original);
      if(take.weight<=cap&&take.value>best){best=take.value;bestPick=take.chosen;}take.bound=fractionalBound(take,items,cap);if(take.weight<=cap&&take.bound>best)push(take);
      BBNode skip=node;skip.level=k;skip.bound=fractionalBound(skip,items,cap);if(skip.bound>best)push(skip);
    };
    while(order==SearchOrder::LEAST_COST?!pq.empty():!dq.empty()){
      BBNode node;if(order==SearchOrder::FIFO){node=dq.front();dq.pop_front();}else if(order==SearchOrder::LIFO){node=dq.back();dq.pop_back();}else{auto id=pq.top().second;pq.pop();node=heapStore[id];}
      if(node.bound<=best) continue;
      auto push=[&](BBNode x){if(order==SearchOrder::LEAST_COST){heapStore.push_back(std::move(x));int id=(int)heapStore.size()-1;pq.push({-heapStore.back().bound,id});}else dq.push_back(std::move(x));};
      process(std::move(node),push);
    }return {best,bestPick,expanded};
}
int fordFulkersonMaxFlow(const std::vector<std::vector<int>>&cap,int s,int t){int n=(int)cap.size();if(s<0||t<0||s>=n||t>=n||s==t)throw std::invalid_argument("invalid flow terminals");for(auto&r:cap)if((int)r.size()!=n)throw std::invalid_argument("capacity matrix must be square");auto residual=cap;int flow=0;while(true){std::vector<int>p(n,-1);std::queue<int>q;q.push(s);p[s]=s;while(!q.empty()&&p[t]<0){int u=q.front();q.pop();for(int v=0;v<n;++v)if(p[v]<0&&residual[u][v]>0){p[v]=u;q.push(v);}}if(p[t]<0)break;int add=std::numeric_limits<int>::max();for(int v=t;v!=s;v=p[v])add=std::min(add,residual[p[v]][v]);for(int v=t;v!=s;v=p[v]){residual[p[v]][v]-=add;residual[v][p[v]]+=add;}flow+=add;}return flow;}
int maximumBipartiteMatching(const std::vector<std::vector<int>>&g,int rightCount){std::vector<int>match(rightCount,-1);std::function<bool(int,std::vector<char>&)>aug=[&](int u,std::vector<char>&seen){for(int v:g[u]){if(v<0||v>=rightCount)throw std::invalid_argument("right vertex out of range");if(seen[v])continue;seen[v]=1;if(match[v]<0||aug(match[v],seen)){match[v]=u;return true;}}return false;};int ans=0;for(int u=0;u<(int)g.size();++u){std::vector<char>seen(rightCount);if(aug(u,seen))++ans;}return ans;}
long long chineseRemainder(const std::vector<long long>&r,const std::vector<long long>&m){
    if(r.size()!=m.size()||r.empty()) throw std::invalid_argument("CRT needs equally sized non-empty arrays");
    long long x=0,mod=1;
    for(size_t i=0;i<r.size();++i){
        if(m[i]<=1) throw std::invalid_argument("moduli must exceed 1");
        long long ri=r[i]%m[i]; if(ri<0)ri+=m[i];
        long long xi=x%m[i]; long long a=ri-xi; if(a<0)a+=m[i];
        long long u,v,g=extendedGcd(mod,m[i],u,v);
        if(a%g) throw std::invalid_argument("inconsistent congruences");
        long long mm=m[i]/g;
        long long rhs=(a/g)%mm;
        long long inv=u%mm; if(inv<0)inv+=mm;
        long long k=modMul(rhs,inv,mm);
        if(mod>LLONG_MAX/mm) throw std::overflow_error("CRT combined modulus exceeds 64-bit range");
        long long newMod=mod*mm;
        long long increment=modMul(mod%newMod,k,newMod);
        x=(x+increment)%newMod;
        mod=newMod;
    }
    return x;
}
std::vector<int> naiveMatch(const std::string&t,const std::string&p){std::vector<int>o;if(p.empty()){for(int i=0;i<=(int)t.size();++i)o.push_back(i);return o;}for(int i=0;i+(int)p.size()<=(int)t.size();++i){int j=0;while(j<(int)p.size()&&t[i+j]==p[j])++j;if(j==(int)p.size())o.push_back(i);}return o;}
std::vector<int> kmpMatch(const std::string&t,const std::string&p){std::vector<int>o;if(p.empty()){for(int i=0;i<=(int)t.size();++i)o.push_back(i);return o;}std::vector<int>l(p.size());for(size_t i=1,len=0;i<p.size();){if(p[i]==p[len])l[i++]=(int)++len;else if(len)len=l[len-1];else l[i++]=0;}for(int i=0,j=0;i<(int)t.size();){if(t[i]==p[j]){++i;++j;if(j==(int)p.size()){o.push_back(i-j);j=l[j-1];}}else if(j)j=l[j-1];else ++i;}return o;}
std::vector<int> rabinKarpMatch(const std::string&t,const std::string&p){std::vector<int>o;int n=t.size(),m=p.size();if(!m){for(int i=0;i<=n;++i)o.push_back(i);return o;}if(m>n)return o;const long long mod=1000000007,base=257;long long h=1,ph=0,th=0;for(int i=0;i<m-1;++i)h=h*base%mod;for(int i=0;i<m;++i){ph=(ph*base+(unsigned char)p[i])%mod;th=(th*base+(unsigned char)t[i])%mod;}for(int i=0;i<=n-m;++i){if(ph==th&&t.compare(i,m,p)==0)o.push_back(i);if(i<n-m){th=((th-(unsigned char)t[i]*h%mod+mod)%mod*base+(unsigned char)t[i+m])%mod;}}return o;}
std::vector<int> finiteAutomatonMatch(const std::string&t,const std::string&p){std::vector<int>o;int m=p.size();if(!m){for(int i=0;i<=(int)t.size();++i)o.push_back(i);return o;}std::vector<std::array<int,256>>d(m+1);for(int c=0;c<256;++c)d[0][c]=0;d[0][(unsigned char)p[0]]=1;int lps=0;for(int q=1;q<=m;++q){d[q]=d[lps];if(q<m){unsigned char c=(unsigned char)p[q];d[q][c]=q+1;lps=d[lps][c];}}int state=0;for(int i=0;i<(int)t.size();++i){state=d[state][(unsigned char)t[i]];if(state==m)o.push_back(i-m+1);}return o;}
}
