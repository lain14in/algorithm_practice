//https://vjudge.net/problem/POJ-3107
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5e4+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
struct E{
    int to,nxt;
}edge[N<<1];
int head[N],cnt,n,d[N],ans[N],num,mx=1e9;
void dfs(int u,int fa){
    d[u]=1;
    int t=0;
    for(int i=head[u];~i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==fa)continue;
        dfs(v,u);
        d[u]+=d[v];
        t=max(t,d[v]);
    }
    t=max(t,n-d[u]);
    if(t<mx){
        mx=t;
        num=0;
        ans[++num]=u;
    }else if(t==mx)ans[++num]=u;
}
void add(int u,int v){
    edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt++;
}
void solve(){
    cin>>n;
    for(int i=0;i<=n;++i)head[i]=-1;
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        add(u,v);add(v,u);
    }
    dfs(1,0);
    sort(ans+1,ans+num+1);
    for(int i=1;i<=num;++i)cout<<ans[i]<<' ';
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