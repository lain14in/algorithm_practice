#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    ll n,ans=0;cin>>n;
    for(ll i=0,t=0,l=0;i<n;++i){
        cin>>t;
        if(t<l)ans+=l-t;
        l=max(l,t);
    }
    cout<<ans;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}