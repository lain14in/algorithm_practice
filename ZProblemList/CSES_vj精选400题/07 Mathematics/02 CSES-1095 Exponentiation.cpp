#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int MOD=1e9+7;
ll qpow(ll a,ll b){
    ll r=1;
    while(b){
        if(b&1)r=r*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return r;
}
void solve(){
    ll a,b;cin>>a>>b;
    cout<<qpow(a,b)<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--)solve();
    return 0;
}