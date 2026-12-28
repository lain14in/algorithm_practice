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
    int n;cin>>n;
    vector<vector<char>>a(n+1,vector<char>(n+1));
    vector<vector<ll>>dp(n+1,vector<ll>(n+1));
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)cin>>a[i][j];
    dp[0][1]=1;//服务dp[1][1]以免覆盖
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)
            if(a[i][j]!='*')dp[i][j]=(dp[i-1][j]+dp[i][j-1])%MOD;
    cout<<dp[n][n];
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