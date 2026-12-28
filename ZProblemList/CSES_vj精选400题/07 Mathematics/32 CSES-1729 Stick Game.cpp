#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n,k;cin>>n>>k;
    vector<int>p(k),dp(n+1);
    for(int i=0;i<k;++i)cin>>p[i];
    sort(p.begin(),p.end());
    dp[0]=0;
    for(int i=1;i<=n;++i){
        for(int j=0;j<k;++j){
            if(p[j]>i)break;
            if(!dp[i-p[j]]){
                dp[i]=1;
                break;
            }
        }
        cout<<(dp[i]?"W":"L");
    }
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