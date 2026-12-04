//状态 DP 优化：减去公共费用，让直访原地保留，再用行最小值压缩转移
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n,m;ll A,B,C;cin>>n>>m>>A>>B>>C;
    vector<vector<ll>>f(m+1,vector<ll>(m+1,INF));//f[u][v]:最近使用u，另一个是v时，相对基准的最小费用
    vector<ll>mn(m+1,INF);//mn[u]:最近使用是u的所有状态中的最小费用
    f[0][0]=mn[0]=0;
    ll ans=0,hit=B-A,miss=C-A;
    for(int i=0;i<n;++i){
        int x;cin>>x;
        for(int u=0;u<=m;++u){//枚举访问x后，缓存中留下的另一个地址u，即当前是(x,u)遍历u
            if(u==x)continue;//同一个地址不会同时占两个缓存位
            ll &cur=f[x][u];
            ll h=min(cur,f[u][x]);//命中：x原来在第一位(x,u)，或在第二位(u,x)
            if(h!=INF)cur=min(cur,h+hit);
            if(mn[u]!=INF)cur=min(cur,mn[u]+miss);
            mn[x]=min(mn[x],cur);
        }
        ans=min(ans,mn[x]);
    }
    cout<<n*A+ans<<'\n';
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
/*
原O(nm^2)的朴素dp：
（优化思路是让直接访问不用更新，再用行最小值省掉一层枚举。）
void solve(){
    int n,m;ll A,B,C;cin>>n>>m>>A>>B>>C;
    vector<vector<ll>>f(m+1,vector<ll>(m+1,INF)),g=f;
    f[0][0]=0;
    for(int i=0;i<n;++i){
        int x;cin>>x;
        for(int u=0;u<=m;++u)
            fill(g[u].begin(),g[u].end(),INF);
        for(int u=0;u<=m;++u){
            for(int v=0;v<=m;++v){
                ll cur=f[u][v];
                if(cur==INF)continue;
                g[u][v]=min(g[u][v],cur+A);
                if(x==u)g[u][v]=min(g[u][v],cur+B);
                else{
                    ll cost=(x==v?B:C);
                    g[x][u]=min(g[x][u],cur+cost);
                }
            }
        }
        f.swap(g);
    }
    ll ans=INF;
    for(int u=0;u<=m;++u)
        for(int v=0;v<=m;++v)
            ans=min(ans,f[u][v]);
    cout<<ans<<'\n';
}
*/