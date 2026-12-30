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
ll dp[N];//dp[i][j]从1~i中选取若干个数字，恰好凑出j的方案数
void solve(){
    int n;cin>>n;
    int sum=n*(n+1)/2;
    if(sum&1){cout<<0;return;}
    int V=sum/2;
    dp[0]=1;
    for(int i=1;i<n;++i)//对称性，固定n在另一个集合当中，所以不需要除以2的逆元
        for(int j=V;j>=i;--j)
            dp[j]=(dp[j]+dp[j-i])%MOD;
    cout<<dp[V];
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