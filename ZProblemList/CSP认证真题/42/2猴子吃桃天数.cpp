#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
ll n,m,k;
bool ck(ll x){
    ll r=n;
    for(int i=1;i<=m;++i){
        r=r-(r*k+99)/100-x;
        if(r<0&&i!=m)return 0;
    }
    return r>=0;
}
void solve(){
    cin>>n>>k>>m;
    ll l=0,r=1e18+1;
    while(l<=r){
        ll mid=(l+r)>>1;
        if(ck(mid))l=mid+1;
        else r=mid-1;
    }
    cout<<r;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--){
        solve();
    }
    return 0;
}