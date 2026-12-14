//https://codeforces.com/problemset/problem/61/E
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,m;
int a[N],tr[N],b[N];
ll L[N],R[N];
void add(int x,int k){
    for(;x<=m;x+=x&-x)
        tr[x]+=k;
}
int query(int x){
    int r=0;
    for(;x;x-=x&-x)
        r+=tr[x];
    return r;
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;++i){
        cin>>a[i];
        b[i]=a[i];
    }
    sort(b+1,b+n+1);
    m=unique(b+1,b+n+1)-b-1;
    for(int i=1;i<=n;++i)
        a[i]=lower_bound(b+1,b+m+1,a[i])-b;
    for(int i=1;i<=n;++i){
        L[i]=i-1-query(a[i]);
        add(a[i],1);
    }
    fill(tr+1,tr+m+1,0);
    for(int i=n;i>=1;--i){
        R[i]=query(a[i]-1);
        add(a[i],1);
    }
    ll ans=0;
    for(int i=1;i<=n;++i)
        ans+=L[i]*R[i];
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