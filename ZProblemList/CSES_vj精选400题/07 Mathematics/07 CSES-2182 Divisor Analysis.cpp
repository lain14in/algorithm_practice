#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int mod=1e9+7;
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
    int n;cin>>n;
    ll num=1,sum=1,prod=1,cnt=1;
    for(int i=1;i<=n;++i){
        ll p,k;cin>>p>>k;
        num=num*(k+1)%mod;
        sum=sum*(qpow(p,k+1)-1)%mod*qpow(p-1,mod-2)%mod;
        ll t=k*(k+1)/2%(mod-1);
        prod=qpow(prod,k+1)*qpow(p,cnt*t%(mod-1))%mod;
        cnt=cnt*(k+1)%(mod-1);
    }
    cout<<num<<' '<<sum<<' '<<prod;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}