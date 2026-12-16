#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5,mod=1e9+7;

void solve(){
    ll n,k,ans=0;cin>>n>>k;
    vector<ll>a(k);
    for(int i=0;i<k;++i)cin>>a[i];
    for(int s=1;s<(1<<k);++s){
        ll p=1;
        int ok=1,c=0;
        for(int i=0;i<k;++i){
            if((s>>i)&1){
                ++c;
                if(p>n/a[i]){
                    ok=0;
                    break;
                }
                p*=a[i];
            }
        }
        if(!ok)continue;
        if(c&1)ans+=n/p;
        else ans-=n/p;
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