#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;

void solve(){
    string s;cin>>s;
    int ans=1,mx=1;
    for(int i=1;i<(int)s.size();++i){
        if(s[i]==s[i-1])++mx;
        else mx=1;
        ans=max(ans,mx);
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