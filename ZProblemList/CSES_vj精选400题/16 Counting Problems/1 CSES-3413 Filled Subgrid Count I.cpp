#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
//dp[i][j]=以(i,j)为右下角的最大同色正方形的数量
void solve(){
    int n,k;cin>>n>>k;
    vector<vector<ll>>dp(n+1,vector<ll>(n+1));
    vector<ll>ans(k);
    vector<vector<char>>c(n+1,vector<char>(n+1));
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j){
            cin>>c[i][j];
            dp[i][j]=1;
            if(c[i][j]==c[i-1][j]&&c[i][j]==c[i][j-1]&&c[i][j]==c[i-1][j-1])
                dp[i][j]+=min({dp[i-1][j],dp[i][j-1],dp[i-1][j-1]});
            ans[c[i][j]-'A']+=dp[i][j];
        }
    for(ll x:ans)cout<<x<<'\n';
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