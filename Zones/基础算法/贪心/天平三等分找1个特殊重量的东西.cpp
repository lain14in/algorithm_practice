//给定n枚戒指，其中一枚偏重，使用两种称量规则和耗时不同的天平，求在最坏情况下找出偏重戒指的最少耗时。
//二等分浪费了天平平衡这一种结果！
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){//三等分：左边重/右边重/平衡，都能判断它在哪一堆，所以一次/3比二分的/2排除更快
    ll n,x,y;cin>>n>>x>>y;
    ll ans=n/2*y;
    for(ll i=1;n>1;++i){//枚举天平1使用次数
        n=(n+2)/3;
        ans=min(ans,i*x+n/2*y);//比较剩下的全部用天平2的耗费
    }
    cout<<ans;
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

//dp：
//a[i]:用i-1次天平1后剩余的需要判断的戒指数
//dp[i]:从a[i]枚戒指中找到偏重戒指的最少耗时
//dp[i]=min(dp[i+1]+x,a[i]/2*y), dp[cnt]=0
// void solve(){
//     ll n,x,y;cin>>n>>x>>y;
//     ll a[50],dp[50];
//     int cnt=0;
//     a[++cnt]=n;
//     while(n>1){
//         n=(n+2)/3;
//         a[++cnt]=n;
//     }
//     dp[cnt]=0;
//     for(int i=cnt-1;i>=1;--i){
//         dp[i]=min(dp[i+1]+x,a[i]/2*y);
//     }
//     cout<<dp[1];
// }

//二分：
// bool ck(ll t){
//     ll m=n;
//     while(1){
//         if(m/2*y<=t)return 1;//剩余时间足够全部使用天平2
//         if(t<x)return 0;//天平2无法在剩余时间内完成，而且也无法再使用天平1
//         t-=x;//使用一次天平1
//         m=(m+2)/3;
//     }
// }
// void solve(){
//     cin>>n>>x>>y;
//     ll L=0,R=n/2*y;
//     while(L<=R){
//         ll mid=(L+R)>>1;
//         if(ck(mid))R=mid-1;
//         else L=mid+1;
//     }
//     cout<<L;
// }

//递归dfs:
// ll dfs(ll n){
//     if(n<=1)return 0;
//     return min(x+dfs((n+2)/3),n/2*y);
// }
// void solve(){
//     cin>>n>>x>>y;
//     cout<<dfs(n);
// }