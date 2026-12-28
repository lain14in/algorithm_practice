#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,MOD=998244353;
const double eps=1e-9,pi=2*acos(0);
ll dp[N];

void solve(){
    ll a,b,m;cin>>a>>b>>m;
    ll t=(b+a-1)/a*a;
    ll ans=0;
    for(int i=0;i<=m;++i)dp[i]=0;
    dp[0]=2;
    for(int i=0;i<=m;++i){
        if(!dp[i])continue;
        ans=max(ans,dp[i]+(m-i)/a);
        if(i+b<=m)dp[i+b]=max(dp[i+b],dp[i]+b/a+1);
        if(i+t<=m)dp[i+t]=max(dp[i+t],dp[i]+t/a+1);
    }
    cout<<ans*160<<'\n';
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