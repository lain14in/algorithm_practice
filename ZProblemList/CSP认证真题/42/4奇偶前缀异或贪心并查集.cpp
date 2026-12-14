//https://oj.shumeng.tech/p/CSP202605D
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int s[N],f[N],dep[N],fa[N],head[N],nxt[N],l[N],ans[N];
pii a[N];
int find(int x){
    while(x!=fa[x]){
        fa[x]=fa[fa[x]];
        x=fa[x];
    }
    return x;
}
void solve(){
    int n,q;cin>>n>>q;
    for(int i=1;i<=n;++i){
        int x;cin>>x;
        s[i+2]=s[i]^x;
    }
    for(int i=1;i<=n+2;++i)a[i]={i&1?s[i]:~s[i],i};
    sort(a+1,a+n+3);
    fill(f+1,f+n+3,n+2);
    for(int i=1;i<=n+1;++i)
        if(a[i].first==a[i+1].first)f[a[i].second]=a[i+1].second-1;
    for(int i=n;i>=1;--i){
        f[i]=min(f[i],f[i+1]);
        if(f[i]<n+2)dep[i]=dep[f[i]]+1;
    }
    for(int i=1;i<=q;++i){
        int r;cin>>l[i]>>r;
        nxt[i]=head[r];
        head[r]=i;
    }
    for(int i=1;i<=n+1;++i)fa[i]=i;
    int p=1;
    for(int r=1;r<=n;++r){
        while(p<=n&&f[p]-1<=r){
            fa[p]=f[p];
            ++p;
        }
        for(int i=head[r];i;i=nxt[i])ans[i]=dep[l[i]]-dep[find(l[i])];
    }
    for(int i=1;i<=q;++i)cout<<ans[i]<<'\n';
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