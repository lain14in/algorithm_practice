#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5,mod=1e9+7;
ll f[N];
void solve(){
    int n;cin>>n;
    f[1]=0,f[2]=1;
    for(ll i=3;i<=n;++i)f[i]=(i-1LL)*(f[i-1]+f[i-2])%mod;
    cout<<f[n];
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}