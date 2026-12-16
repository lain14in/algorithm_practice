#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5,mod=1e9+7;
ll inv2;
ll qpow(ll a,ll b){
    ll r=1;
    while(b){
        if(b&1)r=r*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return r;
}
void solve(){
    ll n,ans=0,l,r;cin>>n;
    for(l=1;l<=n;l=r+1){
        r=n/(n/l);
        ans=(ans+(r-l+1)%mod*((n/l%mod)*((l+r)%mod)%mod)%mod*inv2%mod)%mod;
    }
    cout<<ans;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    inv2=qpow(2,mod-2);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}