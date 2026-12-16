#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    int n;cin>>n;
    if(n==1){cout<<1;return;}
    if(n==2||n==3){cout<<"NO SOLUTION";return;}
    if(n==4){cout<<"3 1 4 2";return;}
    for(int i=1;i<=n;i+=2)cout<<i<<' ';
    for(int i=2;i<=n;i+=2)cout<<i<<' ';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}