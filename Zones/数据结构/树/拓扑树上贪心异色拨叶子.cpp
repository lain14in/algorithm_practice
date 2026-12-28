//https://ac.nowcoder.com/acm/contest/140489/F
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

void solve(){
    int n;cin>>n;
    string s;cin>>s;
    s=" "+s;
    vector<vector<int>>g(n+1);
    vector<int>deg(n+1),vis(n+1);
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
        ++deg[u],++deg[v];
        if(s[u]!=s[v])vis[u]=vis[v]=1;//异色边
    }
    queue<int>q;
    for(int i=1;i<=n;++i)
        if(deg[i]==1&&!vis[i])q.push(i);
    while(!q.empty()){//剥离无关叶子（遇到异色边的点就停下）
        int u=q.front();q.pop();
        deg[u]=0;
        for(int v:g[u]){
            if(!deg[v])continue;
            --deg[v];
            if(deg[v]==1&&!vis[v])q.push(v);
        }
    }
    int ans=0;
    for(int i=1;i<=n;++i)
        if(deg[i]>1)++ans;
    cout<<max(ans,1);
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