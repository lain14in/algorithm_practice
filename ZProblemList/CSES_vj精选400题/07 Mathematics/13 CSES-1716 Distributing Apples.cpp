#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5,mod=1e9+7;
ll fac[2*N],invfac[2*N];
ll qpow(ll a,ll b){
    ll r=1;
    while(b){
        if(b&1)r=r*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return r;
}
void init(int n){
    fac[0]=1;
    for(int i=1;i<=n;++i)fac[i]=fac[i-1]*i%mod;
    invfac[n]=qpow(fac[n],mod-2);
    for(int i=n;i>=1;--i)invfac[i-1]=invfac[i]*i%mod;
}
ll C(int n,int m){
    if(m<0||m>n)return 0;
    return fac[n]*invfac[m]%mod*invfac[n-m]%mod;
}
void solve(){
    init(2*N-3);
    int a,b;cin>>a>>b;
    cout<<C(a+b-1,b);
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}