#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5,mod=1e9+7;
unordered_map<char,ll>mp;
ll fac[N];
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
}
void solve(){
    init(N-1);
    string s;cin>>s;
    for(char c:s)++mp[c-'a'];
    ll ans=fac[s.size()];
    for(auto it=mp.begin();it!=mp.end();++it)
        ans=ans*qpow(fac[it->second],mod-2)%mod;
    cout<<ans;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}