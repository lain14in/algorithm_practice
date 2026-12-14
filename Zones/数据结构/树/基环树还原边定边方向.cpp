//https://ac.nowcoder.com/acm/contest/145255/E
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
vector<pii>g[N];
void solve(){
    int n,st,ed;cin>>n>>st>>ed;
    vector<pii>ans(n+1);
    for(int i=1;i<=n;++i){
        int u,v;cin>>u>>v;
        g[u].push_back({v,i});
        g[v].push_back({u,i});
        ans[i]={u,v};//初始化边方向，这里其实可以省去，后面会给
    }
    vector<int>cnt(n+1),fa(n+1),id(n+1),vis(n+1);
    queue<int>q;
    q.push(st);
    cnt[st]=1;
    int a=0,b=0,k=0;
    while(!q.empty()){
        int u=q.front();q.pop();
        for(auto [v,i]:g[u]){
            if(v==fa[u])continue;
            if(cnt[v]){//唯一的那个造成基环树的非树边
                a=u,b=v,k=i;
                continue;
            }
            cnt[v]=cnt[u]+1;
            fa[v]=u,id[v]=i;
            ans[i]={u,v};
            q.push(v);
        }
    }
    for(int u=ed;u;u=fa[u])vis[u]=1;//标记st->ed主路径
    int x=a,y=b;//找非树边链两端分别连接路径的位置
    while(!vis[x])x=fa[x];
    while(!vis[y])y=fa[y];
    if(x==y){cout<<"-1";return;}
    if(cnt[x]>cnt[y])swap(a,b);
    ans[k]={a,b};//处理非树边方向
    while(!vis[b]){//把终点侧的边反向
        ans[id[b]]={b,fa[b]};
        b=fa[b];
    }
    for(int i=1;i<=n;++i)cout<<ans[i].first<<' '<<ans[i].second<<'\n';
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