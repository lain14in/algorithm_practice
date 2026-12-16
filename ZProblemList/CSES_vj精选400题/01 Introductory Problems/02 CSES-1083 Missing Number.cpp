#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    int n;cin>>n;
    vector<bool>a(n+1);
    for(int i=1,t;i<n;++i)cin>>t,a[t]=1;
    for(int i=1;i<=n;++i)if(a[i]==0)cout<<i;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}