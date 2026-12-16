//https://codeforces.com/contest/2297/problem/D1
//最大公因数入手
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
//找总和不变量
//每次操作使总和变化n-1-km，因此总和对g=gcd(n-1,m)取模始终不变。
//求不超过理论最大值mx且与原总和s模g同余的最大整数，即mx-(mx-s)%g。
void solve(){
    ll n,m,s=0,ans=0;cin>>n>>m;
    for(ll i=1,a;i<=n;++i)cin>>a,s+=a;
    ll mx=n*(m-1),g=__gcd(n,m-1);
    ans=mx-(mx-s)%g;
    cout<<ans<<'\n';
}
//找缺口不变量
//统计所有元素距离最大值m-1的总缺口d，每次操作使缺口变化km-(n-1)，因此缺口对g取模不变。
//最小可达缺口为d%g，所以答案为mx-d%g。
// void solve2(){
//     ll n,m,d=0,ans=0;cin>>n>>m;
//     for(ll i=1,a;i<=n;++i)cin>>a,d+=m-1-a;
//     ll mx=n*(m-1),g=__gcd(n-1,m);
//     ans=mx-d%g;
//     cout<<ans<<'\n';
// }
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}