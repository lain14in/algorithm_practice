#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5e3+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int dp[N][N];//s的前i个字符变成t的前j个字符的最少操作次数
void solve(){
    string s,t;cin>>s>>t;
    int n=s.size(),m=t.size();
    s=" "+s,t=" "+t;
    for(int i=0;i<=n;++i)dp[i][0]=i;//全删
    for(int j=0;j<=m;++j)dp[0][j]=j;//全插
    for(int i=1;i<=n;++i)
        for(int j=1;j<=m;++j)
            dp[i][j]=min({dp[i-1][j]+1,dp[i][j-1]+1,dp[i-1][j-1]+(s[i]!=t[j])});//删/插/换和留
    cout<<dp[n][m];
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