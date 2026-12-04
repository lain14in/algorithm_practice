//https://atcoder.jp/contests/abc486/tasks/abc486_d
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n;cin>>n;
    vector<ll>a(n+1),b(n+1);
    for(int i=1;i<=n;++i)cin>>a[i]>>b[i];
    int lim=a[n]-1;
    if(n<=lim){cout<<"-1";return;}
    vector<ll>dp(a[n],INF);dp[0]=0;
    for(int i=1;i<n;++i){
        for(int j=min(i-1,lim-1);j>=a[i]-1;--j)//倒序避免重复打怪
            if(dp[j]!=INF)dp[j+1]=min(dp[j+1],dp[j]+b[i]);
    }
    if(dp[lim]==INF){cout<<-1;return;}
    cout<<dp[lim]+b[n];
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