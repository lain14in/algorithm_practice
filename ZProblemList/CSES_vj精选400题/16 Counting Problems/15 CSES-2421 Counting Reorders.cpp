//容斥原理的指数是强制满足的坏事件数量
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
ll fac[N],invfac[N];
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
    string s;cin>>s;
    int n=s.size();
    vector<int>cnt(26);
    for(char c:s)++cnt[c-'a'];
    vector<ll>dp(n+1);
    dp[0]=1;
    int sum=0;
    for(int c:cnt){
        if(!c)continue;
        vector<ll>ndp(n+1);
        for(int i=0;i<=sum;++i){
            if(!dp[i])continue;
            for(int j=1;j<=c;++j){
                ll x=dp[i]*C(c-1,j-1)%MOD*C(i+j,j)%MOD;
                if((c-j)&1)ndp[i+j]=(ndp[i+j]-x+MOD)%MOD;
                else ndp[i+j]=(ndp[i+j]+x)%MOD;
            }
        }
        sum+=c;
        dp.swap(ndp);
    }
    ll ans=0;
    for(ll x:dp)ans=(ans+x)%MOD;
    cout<<ans;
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