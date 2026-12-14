//https://www.luogu.com.cn/problem/P12037
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n;cin>>n;
    vector<db>s(n+2);
    s[0]=pi/4;
    s[1]=log(2.)/2;//log(x)是e为底；log2(x)是2为底；log10(x)是10为底；log1p(x)是求ln(1+x)
    for(int i=2;i<=n;++i)s[i]=1./(i-1)-s[i-2];
    db ans=0;
    for(int i=0;i<=n;++i){
        int a;cin>>a;
        ans+=a*s[i];//积分的线性
    }
    cout<<fixed<<setprecision(15)<<ans;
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