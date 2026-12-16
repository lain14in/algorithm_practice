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
int head[N<<1],f[N][20],deep[N],cnt;
struct E{
    int to,nxt;
}edge[N<<1];
void addedge(int u,int v){
    edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt++;
}
void dfs(int x,int fa){
    deep[x]=deep[fa]+1;
    f[x][0]=fa;
    for(int i=1;(1<<i)<=deep[x];++i)f[x][i]=f[f[x][i-1]][i-1];
    for(int i=head[x];~i;i=edge[i].nxt)
        if(edge[i].to!=fa)dfs(edge[i].to,x);
}
int LCA(int x,int y){
    if(deep[x]<deep[y])swap(x,y);//记x更深
    for(int i=19;i>=0;--i)//x向上倍增让x、y同深
        if(deep[x]-(1<<i)>=deep[y])x=f[x][i];
    if(x==y)return y;//y就是x的祖先
    for(int i=19;i>=0;--i)//一起向上跳，过了就换更小的i跳2^i
        if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
    return f[x][0];
}
void solve(){
    for(int i=0;i<=N;++i)head[i]=-1;
    int n,m,root;cin>>n>>m>>root;
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        addedge(u,v);addedge(v,u);
    }
    dfs(root,0);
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