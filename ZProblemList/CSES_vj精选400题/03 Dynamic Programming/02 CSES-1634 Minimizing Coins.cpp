#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n,x;cin>>n>>x;
    vector<int>c(n+1),dp(x+1,1e9);
    for(int i=1;i<=n;++i)cin>>c[i];
    dp[0]=0;
    for(int i=1;i<=x;++i)
        for(int j=1;j<=n;++j)
            if(i>=c[j])dp[i]=min(dp[i],dp[i-c[j]]+1);
    if(dp[x]==1e9)cout<<"-1";
    else cout<<dp[x];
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