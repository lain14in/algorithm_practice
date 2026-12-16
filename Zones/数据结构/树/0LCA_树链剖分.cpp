//https://www.luogu.com.cn/problem/P3379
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
int head[N],cnt,deep[N],sz[N],son[N],top[N],f[N];
void addedge(int u,int v){
    edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt++;
}
void dfs1(int x,int fa){
    deep[x]=deep[fa]+1;
    f[x]=fa;
    sz[x]=1;
    for(int i=head[x];~i;i=edge[i].nxt){
        int y=edge[i].to;
        if(y==fa)continue;
        f[y]=x;
        dfs1(y,x);
        sz[x]+=sz[y];
        if(!son[x]||sz[son[x]]<sz[y])son[x]=y;
    }
}
void dfs2(int x,int topx){
    top[x]=topx;
    if(!son[x])return;
    dfs2(son[x],topx);
    for(int i=head[x];~i;i=edge[i].nxt){
        int y=edge[i].to;
        if(y!=f[x]&&y!=son[x])dfs2(y,y);
    }
}
int LCA(int x,int y){
    while(top[x]!=top[y]){
        if(deep[top[x]]<deep[top[y]])swap(x,y);
        x=f[top[x]];
    }
    return deep[x]<deep[y]?x:y;
}
void solve(){
    int n,m,root;cin>>n>>m>>root;
    for(int i=1;i<=n;++i)head[i]=-1;
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        addedge(u,v);addedge(v,u);
    }
    dfs1(root,0);
    dfs2(root,root);
    while(m--){
        int a,b;cin>>a>>b;
        cout<<LCA(a,b)<<'\n';
    }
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