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
int h[N],s[N],dp[N];
void solve(){
    int n,x;cin>>n>>x;
    for(int i=1;i<=n;++i)cin>>h[i];
    for(int i=1;i<=n;++i)cin>>s[i];
    for(int i=1;i<=n;++i)
        for(int j=x;j>=h[i];--j)
            dp[j]=max(dp[j],dp[j-h[i]]+s[i]);
    cout<<dp[x];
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