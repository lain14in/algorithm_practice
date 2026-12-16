#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    int n;cin>>n;
    cout<<"0\n";
    for(ll i=2;i<=n;++i)cout<<i*i*(i*i-1)/2-4*(i-1)*(i-2)<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}