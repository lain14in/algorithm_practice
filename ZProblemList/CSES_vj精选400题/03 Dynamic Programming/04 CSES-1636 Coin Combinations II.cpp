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
ll dp[N],c[N];
void solve(){
    int n,x;cin>>n>>x;
    dp[0]=1;
    for(int i=1;i<=n;++i)cin>>c[i];
    for(int i=1;i<=n;++i)
        for(int j=c[i];j<=x;++j)
            dp[j]=(dp[j]+dp[j-c[i]])%MOD;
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