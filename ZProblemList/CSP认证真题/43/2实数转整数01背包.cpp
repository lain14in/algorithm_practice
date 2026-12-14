//https://oj.shumeng.tech/p/CSP202609B
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=100+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
void solve(){
    int n,m;db q;
    cin>>n>>m>>q;
    vector<int>v(n+1),w(n+1);
    for(int i=1;i<=n;++i)cin>>v[i];
    for(int i=1;i<=n;++i){
        db x;cin>>x;
        w[i]=round(x*10);//放大10倍 四舍五入round()
        w[i]*=w[i];//方差作为重量
    }
    ll Q=round(q*1000);
    int V=100000000LL*m*m/(Q*Q);//背包容量 q10^3倍 方差重量10^2倍 所以10^8LL
    vector<int>dp(V+1);
    for(int i=1;i<=n;++i)
        for(int j=V;j>=w[i];--j)//4*10^6
            dp[j]=max(dp[j],dp[j-w[i]]+v[i]);
    cout<<dp[V]<<'\n';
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