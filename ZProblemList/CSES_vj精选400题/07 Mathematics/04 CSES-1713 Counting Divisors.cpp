#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int MOD=1e9+7;

void solve(){
    int x,i,ans=0;cin>>x;
    for(i=1;i*i<x;++i){
        if(x%i==0)ans+=2;
    }
    if(i*i==x)++ans;
    cout<<ans<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--)solve();
    return 0;
}