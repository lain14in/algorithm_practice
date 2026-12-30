#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int a[N];
ll dp[N][105];//dp[i][j]:前i个位置中,第i个位置填j的合法方案数
void solve(){
    int n,m;cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int j=1;j<=m;++j)
        if(a[1]==0||a[1]==j)dp[1][j]=1;
    for(int i=2;i<=n;++i)
        for(int j=1;j<=m;++j)
            if(a[i]==0||a[i]==j)dp[i][j]=(dp[i-1][j-1]+dp[i-1][j]+dp[i-1][j+1])%MOD;
    ll ans=0;
    for(int j=0;j<=m;++j)ans=(ans+dp[n][j])%MOD;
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