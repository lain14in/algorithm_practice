#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n,a,b;cin>>n>>a>>b;
    vector<vector<long double>>dp(n+1,vector<long double>(6*n+1));
    dp[0][0]=1;
    for(int i=1;i<=n;++i)
        for(int j=i;j<=6*i;++j)
            for(int k=1;k<=6&&k<=j;++k)
                dp[i][j]+=dp[i-1][j-k]/6;
    long double ans=0;
    for(int i=a;i<=b;++i)ans+=dp[n][i];
    cout<<fixed<<setprecision(6)<<ans;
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