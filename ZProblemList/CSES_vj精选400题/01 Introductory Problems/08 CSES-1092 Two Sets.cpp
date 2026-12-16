#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    ll n;cin>>n;
    vector<bool>a(n+1);
    ll s=(1+n)*n/2,c=0;
    if(s&1){cout<<"NO\n";return;}
    cout<<"YES\n";
    s/=2;
    for(int i=n;i>=1;--i){
        a[i]=1,++c;
        s-=i;
        if(s<i){if(s)a[s]=1,++c;break;}
    }
    cout<<c<<'\n';
    for(int i=1;i<=n;++i)if(a[i]==1)cout<<i<<' ';
    cout<<'\n'<<n-c<<'\n';
    for(int i=1;i<=n;++i)if(a[i]==0)cout<<i<<' ';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}