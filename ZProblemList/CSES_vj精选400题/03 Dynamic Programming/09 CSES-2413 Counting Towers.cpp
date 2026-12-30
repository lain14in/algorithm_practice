#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll dp[N][2];//dp[i][0]:第i层同块积木 dp[i][1]:第i层不同块积木
void init(){
    dp[1][0]=dp[1][1]=1;
    for(int i=2;i<N;++i){//状态:上一层怎么延伸
        dp[i][0]=(2*dp[i-1][0]+dp[i-1][1])%MOD;
        dp[i][1]=(dp[i-1][0]+4*dp[i-1][1])%MOD;
    }
}
void solve(){
    int n;cin>>n;
    cout<<(dp[n][0]+dp[n][1])%MOD<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}