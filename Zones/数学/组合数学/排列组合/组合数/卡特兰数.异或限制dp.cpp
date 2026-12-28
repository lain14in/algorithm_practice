//https://ac.nowcoder.com/acm/contest/144700/E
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
ll ct[N],dp[N];
ll qpow(ll a,ll b){
    ll r=1;
    while(b){
        if(b&1)r=r*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return r;
}
void init(){
    ct[0]=dp[0]=1;
    for(int i=1;i<N;++i)
        ct[i]=ct[i-1]*(4*i-2)%MOD*qpow(i+1,MOD-2)%MOD;
    for(int i=2;i<N;++i)
        for(int k=2;k<=i;++k)
            dp[i]=(dp[i]+2*ct[k-1]*dp[i-k]%MOD)%MOD;
}
void solve(){
    int n;cin>>n;
    cout<<dp[n]<<'\n';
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
//将两行递增序列的分配转化为 +1/-1 路径，利用异或限制排除两步回零的情况，再按回零位置分段，用卡特兰数计算每段方案数，
//最后通过 DP 枚举最后一段的长度统计答案。