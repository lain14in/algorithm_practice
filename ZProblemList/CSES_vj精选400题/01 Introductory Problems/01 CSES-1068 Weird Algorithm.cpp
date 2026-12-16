#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    ll n;cin>>n;
    while(n!=1){
        cout<<n<<' ';
        if(n&1)n=n*3+1;
        else n/=2;
    }
    cout<<'1';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}