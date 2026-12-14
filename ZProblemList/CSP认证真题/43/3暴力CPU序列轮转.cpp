#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=100+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,m,T,t[N],a[N],st[N],ans[N];
int id[N],rem[N];
bool like[N][N];
queue<int>q[N];
void solve(){
    cin>>n>>m>>T;
    for(int i=1;i<=m;++i)cin>>t[i];
    for(int i=1,k,x;i<=n;++i){
        cin>>a[i]>>k;
        while(k--)cin>>x,like[i][x]=1;
        q[(i-1)%m+1].push(i);
        st[i]-=1;
    }
    int cnt=0;
    for(int now=0;cnt<n;++now){
        for(int i=1;i<=m;++i){
            int j=(i-1+now/T)%m+1;
            if(!id[i]){
                if(q[j].empty())continue;
                id[i]=q[j].front();
                q[j].pop();
                rem[i]=t[i];
                if(st[id[i]]==-1)st[id[i]]=now;
            }
            int x=id[i];
            a[x]-=1+like[x][i];
            --rem[i];
            if(a[x]<=0){
                ans[x]=now+1-st[x];
                ++cnt;
                id[i]=0;
            }else if(!rem[i]){
                q[j].push(x);
                id[i]=0;
            }
        }
    }
    for(int i=1;i<=n;++i)cout<<ans[i]<<' ';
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