//二分贪心LIS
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
int dp[N];//长度为i的严格上升子序列的最小结尾数字
void solve(){
    int n;cin>>n;
    int len=0;
    for(int i=1;i<=n;++i){
        int x;cin>>x;
        int p=lower_bound(dp+1,dp+len+1,x)-dp;//>x严格lower;  >=x非严格upper
        dp[p]=x;//更新长度p的最小结尾
        len=max(len,p);
    }
    cout<<len;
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
//可还原版：
// int a[N],dp[N],pos[N],pre[N];
// //a[i]：原数组
// //dp[i]：长度为i的严格递增子序列的最小结尾
// //pos[i]：dp[i]对应的原数组下标
// //pre[i]：a[i]对应的前驱下标
// void solve(){
//     int n;cin>>n;
//     int len=0;
//     for(int i=1;i<=n;++i){
//         cin>>a[i];
//         int p=lower_bound(dp+1,dp+len+1,a[i])-dp;
//         pre[i]=pos[p-1];//记录前驱，即长度为p-1的最小结尾所在位置
//         dp[p]=a[i];//更新长度为p的最小结尾
//         pos[p]=i;//记录新的结尾下标
//         len=max(len,p);
//     }
//     vector<int>ans;
//     for(int i=pos[len];i;i=pre[i])//从最长序列的结尾倒推
//         ans.push_back(a[i]);
//     reverse(ans.begin(),ans.end());//反转得到正序
//     cout<<len<<'\n';
//     for(int x:ans)cout<<x<<' ';
// }

//朴素dp  O(n^2)
// dp[i]以a[i]结尾的最长上升子序列长度
// void solve(){
//     int n;cin>>n;
//     vector<int>a(n+1),dp(n+1,1);
//     for(int i=1;i<=n;++i)cin>>a[i];
//     int ans=0;
//     for(int i=1;i<=n;++i){
//         for(int j=1;j<i;++j)
//             if(a[j]<a[i])
//                 dp[i]=max(dp[i],dp[j]+1);
//         ans=max(ans,dp[i]);
//     }
//     cout<<ans;
// }