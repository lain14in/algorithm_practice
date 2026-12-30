//给定一张无向带权图，每条边有通行时间和最晚通行完成时间。从节点 1 出发，至少访问所有节点一次并最终返回节点 1，
//允许重复经过节点和边。求满足时间限制的最短总用时及对应的最短路线数量，无解输出 IMPOSSIBLE。
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=16,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
struct E{
    int v;
    ll d,T;
};
struct Node{
    ll t;
    int s,u;
    bool operator<(const Node &b)const{
        return t>b.t;
    }
};
vector<E>g[N];
ll dis[1<<N][N];
ull cnt[1<<N][N];
void solve(){
    int n,m;cin>>n>>m;
    for(int i=1;i<=m;++i){
        int u,v;ll d,T;cin>>u>>v>>d>>T;
        --u,--v;
        g[u].push_back({v,d,T});
        g[v].push_back({u,d,T});
    }
    for(int i=0;i<(1<<n);++i)fill(dis[i],dis[i]+n,INF);
    priority_queue<Node>q;
    dis[1][0]=0;
    cnt[1][0]=1;
    q.push({0,1,0});
    while(!q.empty()){
        auto [t,s,u]=q.top();q.pop();
        if(t!=dis[s][u])continue;
        for(auto [v,d,T]:g[u]){
            if(t+d>T)continue;
            int ns=s|(1<<v);
            if(dis[ns][v]>t+d){
                dis[ns][v]=t+d;
                cnt[ns][v]=cnt[s][u];
                q.push({t+d,ns,v});
            }else if(dis[ns][v]==t+d){
                cnt[ns][v]+=cnt[s][u];
            }
        }
    }
    int S=(1<<n)-1;
    if(dis[S][0]==INF)cout<<"IMPOSSIBLE";
    else cout<<dis[S][0]<<' '<<cnt[S][0];
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
//看到n<=16且要求访问所有节点，想到用二进制状态压缩记录已访问的节点集合。
//由于允许重复经过节点，访问集合可能不变，状态之间可能形成环，无法直接使用普通状压DP。
//因此将(s,u)看作图中的新节点，表示已访问集合为s、当前位置为u，在状态图上运行Dijkstra。
//转移时判断道路是否超时，用s|(1<<v)更新访问集合，同时维护最短距离和最短路方案数。
//最后输出访问全部节点并回到起点的状态对应的答案。