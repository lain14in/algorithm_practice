//https://www.luogu.com.cn/problem/P3128
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
struct E{int to,nxt;}edge[N<<1];
int head[N<<1],D[N],deep[N],f[N][20],ans,cnt;
void addedge(int u,int v){
    edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt++;
}
void dfs1(int x,int fa){
    deep[x]=deep[fa]+1;
    f[x][0]=fa;
    for(int i=1;(1<<i)<=deep[x];++i)
        f[x][i]=f[f[x][i-1]][i-1];
    for(int i=head[x];~i;i=edge[i].nxt)
        if(edge[i].to!=fa)dfs1(edge[i].to,x);
}
int LCA(int x,int y){
    if(deep[x]<deep[y])swap(x,y);
    for(int i=19;i>=0;--i)
        if(deep[x]-(1<<i)>=deep[y])x=f[x][i];
    if(x==y)return y;
    for(int i=19;i>=0;--i)
        if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
    return f[x][0];
}
void dfs2(int u,int fa){
    for(int i=head[u];~i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==fa)continue;
        dfs2(v,u);
        D[u]+=D[v];
    }
    ans=max(ans,D[u]);
}
void solve(){
    int n,m;cin>>n>>m;
    for(int i=1;i<=n;++i)head[i]=-1;
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        addedge(u,v);addedge(v,u);
    }
    dfs1(1,0);
    for(int i=1;i<=m;++i){
        int a,b;cin>>a>>b;
        int lca=LCA(a,b);
        ++D[a],++D[b],--D[lca],--D[f[lca][0]];
    }
    dfs2(1,0);
    cout<<ans;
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