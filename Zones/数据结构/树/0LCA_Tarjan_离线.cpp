////https://www.luogu.com.cn/problem/P3379
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int fa[N],head[N],cnt,headq[N],cntq,ans[N];
bool vis[N];
struct E{
    int to,nxt,num;
}edge[N<<1],query[N<<1];
void addedge(int u,int v){
    edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt++;
}
void addq(int x,int y,int num){
    query[cntq].num=num;
    query[cntq].to=y;
    query[cntq].nxt=headq[x];
    headq[x]=cntq++;
}
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
void tarjan(int x){
    vis[x]=1;
    for(int i=head[x];~i;i=edge[i].nxt){
        int y=edge[i].to;
        if(vis[y])continue;
        tarjan(y);
        fa[y]=x;
    }
    for(int i=headq[x];~i;i=query[i].nxt){
        int y=query[i].to;
        if(vis[y])ans[query[i].num]=find(y);
    }
}
void solve(){
    int n,m,root;cin>>n>>m>>root;
    for(int i=0;i<=n;++i)head[i]=headq[i]=-1;
    for(int i=1;i<n;++i){
        fa[i]=i;
        int u,v;cin>>u>>v;
        addedge(u,v);addedge(v,u);
    }
    fa[n]=n;
    for(int i=1;i<=m;++i){
        int a,b;cin>>a>>b;
        addq(a,b,i);addq(b,a,i);
    }
    tarjan(root);
    for(int i=1;i<=m;++i)cout<<ans[i]<<'\n';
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