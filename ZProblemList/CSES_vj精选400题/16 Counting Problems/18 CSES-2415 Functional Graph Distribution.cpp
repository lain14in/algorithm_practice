#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5000+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll fac[N],invfac[N],dp[N],ans[N];//dp[i][j]表示i个不同节点组成j个环的方案数(第一类斯特林数)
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
    fac[0]=1;
    for(int i=1;i<N;++i)fac[i]=fac[i-1]*i%MOD;
    invfac[N-1]=qpow(fac[N-1],MOD-2);
    for(int i=N-1;i>=1;--i)invfac[i-1]=invfac[i]*i%MOD;
}
ll C(int n,int m){
    if(n<m||m<0)return 0;
    return fac[n]*invfac[m]%MOD*invfac[n-m]%MOD;
}
void solve(){
    int n;cin>>n;
    dp[0]=1;
    for(int i=1;i<=n;++i){//枚举环上节点数量
        ll f=(i==n?1:i*qpow(n,n-i-1)%MOD);//有根森林数量
        ll t=C(n,i)*f%MOD;//选择环上节点并构造森林
        for(int j=i;j>=1;--j){//第一类斯特林数
            dp[j]=(dp[j-1]+(i-1)*dp[j])%MOD;
            ans[j]=(ans[j]+t*dp[j])%MOD;
        }
        dp[0]=0;//非空排列不可能有0个环
    }
    for(int i=1;i<=n;++i)cout<<ans[i]<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int T=1;
    // cin>>T;
    while(T--){
        solve();
    }
    return 0;
}