//https://atcoder.jp/contests/abc486/tasks/abc486_e
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
//边权严格递增，排序后按照边权从小到大枚举边
//同组之间禁止转移，不同组之间允许从小权值向大权值转移。这就是分组延迟更新的核心。
struct E{
    int u,v,w;
    bool operator<(E &B){return w<B.w;}
};
void solve(){
    int n,m;cin>>n>>m;
    vector<E>e(m);
    vector<ll>dp(n+1),f(n+1);
    for(auto &[u,v,w]:e)cin>>u>>v>>w;
    sort(e.begin(),e.end());
    for(int i=0,j;i<m;i=j){
        j=i;
        while(j<m&&e[j].w==e[i].w)++j;//同等边权大小的一组
        for(int k=i;k<j;++k){//计算转移，暂时不更新dp，保证严格单增
            auto [u,v,w]=e[k];
            f[u]=max(f[u],dp[v]+w);
            f[v]=max(f[v],dp[u]+w);
        }
        for(int k=i;k<j;++k){//统一更新dp
            auto [u,v,w]=e[k];
            dp[u]=max(dp[u],f[u]);
            dp[v]=max(dp[v],f[v]);
        }
    }
    cout<<*max_element(dp.begin(),dp.end())<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}