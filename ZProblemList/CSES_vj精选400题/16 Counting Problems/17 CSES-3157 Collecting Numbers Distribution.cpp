#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5000+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll dp[N];//dp[i][j]表示长度为i的排列中，恰好有j个极大连续递增段的方案数。
void solve(){
    int n;cin>>n;
    dp[1]=1;
    for(int i=2;i<=n;++i)
        for(int j=i;j>=1;--j)
            dp[j]=(j*dp[j]+(i-j+1)*dp[j-1])%MOD;
    for(int i=1;i<=n;++i)cout<<dp[i]<<'\n';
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