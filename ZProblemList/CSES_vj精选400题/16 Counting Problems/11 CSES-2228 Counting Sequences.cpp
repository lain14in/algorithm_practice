/*
k种颜色给n个位置染色，每个位置恰好一种颜色，允许重复。
1.不要求每种颜色都出现，乘法原理，ans=k^n。
2.要求每种颜色至少出现一次，容斥原理，ans=Σ(-1)^i*C(k,i)*(k-i)^n。
3.要求恰好出现m种颜色，先选颜色再容斥，ans=C(k,m)*Σ(-1)^i*C(m,i)*(m-i)^n。
*/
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
    int n,k;cin>>n>>k;
    ll ans=0;
    for(int i=0;i<=k;++i){
        if(i&1)ans=(ans-C(k,i)*qpow(k-i,n)%MOD+MOD)%MOD;
        else ans=(ans+C(k,i)*qpow(k-i,n)%MOD)%MOD;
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