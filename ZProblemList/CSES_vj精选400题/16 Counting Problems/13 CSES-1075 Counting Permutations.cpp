/*
求1~n的排列中，相邻数字之差的绝对值不为1的方案数。
1.正难则反，容斥枚举选中i对必须相邻的连续数字，奇减偶加。
2.将n-1对相邻限制看成01序列，枚举i个1形成j个连续块。
3.隔板法，将i个1分成j个非空连续块，方案数C(i-1,j-1)。
4.插空法，将j个块插入n-1-i个0的n-i个空隙，方案数C(n-i,j)。
5.捆绑法，每个块可以正序或倒序，捆绑后剩n-i个对象全排列，方案数2^j*(n-i)!。
ans=n!+Σ(-1)^i*(n-i)!*ΣC(i-1,j-1)*C(n-i,j)*2^j。
*/
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1000+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll fac[N],invfac[N],pw[N];//pw处理2的幂，ll太大位运算<<不够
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
    fac[0]=invfac[0]=pw[0]=1;
    for(int i=1;i<N;++i){
        fac[i]=fac[i-1]*i%MOD;
        pw[i]=pw[i-1]*2%MOD;
    }
    invfac[N-1]=qpow(fac[N-1],MOD-2);
    for(int i=N-1;i>=1;--i)
        invfac[i-1]=invfac[i]*i%MOD;
}
ll C(int n,int m){
    if(n<m||m<0)return 0;
    return fac[n]*invfac[m]%MOD*invfac[n-m]%MOD;
}
void solve(){
    int n;cin>>n;
    ll ans=fac[n];
    for(int i=1;i<=n-1;++i){
        ll sum=0;
        for(int j=1;j<=min(i,n-i);++j)
            sum=(sum+C(i-1,j-1)*C(n-i,j)%MOD*pw[j]%MOD)%MOD;
        sum=sum*fac[n-i]%MOD;
        if(i&1)ans=(ans-sum+MOD)%MOD;
        else ans=(ans+sum)%MOD;
    }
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