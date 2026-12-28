#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,MOD=998244353;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n,k;cin>>n>>k;
    vector<ll>a(n);
    for(ll &x:a)cin>>x;
    sort(a.begin(),a.end());
    ll ans=a.back()%MOD;
    for(int i=n-2;i>=k-2;i-=k-1){
        if(a[i-k+2]==0)break;
        for(int j=i;j>=i-k+2;--j)ans=ans*a[j]%MOD;
    }
    cout<<ans<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}