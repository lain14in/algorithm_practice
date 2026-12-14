//https://oj.shumeng.tech/p/CSP202609A
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=100+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
db mu,s,x[N],p[N],smu,ss;
void solve(){
    int n,m,k;cin>>n>>m>>k;
    for(int i=1;i<=n;++i)cin>>mu,smu+=mu;
    for(int i=1;i<=n;++i)cin>>s,ss+=s*s;
    for(int i=1;i<=k;++i)cin>>x[i];
    for(int i=1;i<=k;++i)cin>>p[i];
    db z=(m-smu)/sqrt(ss),t=z-x[1];
    int ans=1;
    for(int i=2;i<=k;++i){
        if(fabs(z-x[i])<t){
            t=z-x[i];
            ans=i;
        }
    }
    cout<<fixed<<setprecision(3)<<p[ans];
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