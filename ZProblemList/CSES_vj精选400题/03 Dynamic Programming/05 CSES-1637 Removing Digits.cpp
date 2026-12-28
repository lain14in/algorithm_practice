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
ll dp[N];
void solve(){
    int n;cin>>n;
    for(int i=1;i<=n;++i){
        dp[i]=INF;
        for(int j=i;j;j/=10){
            int t=j%10;
            if(t)dp[i]=min(dp[i],dp[i-t]+1);
        }
    }
    cout<<dp[n];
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