#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=long double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
void solve(){
    int n,k;cin>>n>>k;
    db ans=0;
    for(int i=1;i<=k;++i){
        db p=1;
        for(int j=1;j<=n;++j)p*=(db)(i-1)/k;
        ans+=1-p;
    }
    cout<<fixed<<setprecision(6)<<ans;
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