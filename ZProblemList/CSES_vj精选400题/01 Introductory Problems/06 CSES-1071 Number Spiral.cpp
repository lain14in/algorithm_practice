#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    ll x,y;cin>>x>>y;
    ll n=max(x,y),d=abs(x-y);
    ll ans=n*n-n+1;
    if(n&1){
        if(x<n&&y==n)ans+=d;
        else if(y<n&&x==n)ans-=d;
    }else{
        if(x<n&&y==n)ans-=d;
        else if(y<n&&x==n)ans+=d;
    }
    cout<<ans<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--)solve();
    return 0;
}