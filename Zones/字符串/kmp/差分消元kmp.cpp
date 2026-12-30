//https://ac.nowcoder.com/acm/contest/27589/C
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
int n,m,nxt[N];//nxt:前后缀对应位置的差模k全部相同的最长真前缀长度
ll a[N],b[N],k;
bool ck1(int i,int j){return (b[i-j]+b[j+1])%k==(b[i]+b[1])%k;}//bb差相同bi-b{j+1}=b{i-j}-b1 (mod k)
bool ck2(int i,int j){return (a[i-j]+b[1])%k==(a[i]+b[j+1])%k;}//ab和相同
void solve(){
    cin>>n>>m>>k;
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<=m;++i)cin>>b[i];
    for(int i=2,j=0;i<=m;++i){
        while(j&&!ck1(i,j))j=nxt[j];
        if(ck1(i,j))++j;
        nxt[i]=j;
    }
    int ans=0;
    for(int i=1,j=0;i<=n;++i){
        while(j&&!ck2(i,j))j=nxt[j];
        if(ck2(i,j))++j;
        if(j==m){
            ++ans;
            j=nxt[j];
        }
    }
    cout<<ans<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
//直接差分写：
// void solve(){
//     cin>>n>>m>>k;
//     for(int i=1;i<=n;i++)cin>>a[i];
//     for(int i=1;i<=m;i++)cin>>b[i];
//     for(int i=1;i<n;i++)a[i]=((a[i+1]-a[i])%k+k)%k;//正向差分
//     for(int i=1;i<m;i++)b[i]=((b[i]-b[i+1])%k+k)%k;//反向差分
//     n--,m--;//差分后长度减一
//     for(int i=2,j=0;i<=m;i++){//求nxt数组
//         while(j&&b[i]!=b[j+1])j=nxt[j];
//         if(b[i]==b[j+1])j++;
//         nxt[i]=j;
//     }
//     int ans=0;
//     for(int i=1,j=0;i<=n;i++){//KMP匹配
//         while(j&&a[i]!=b[j+1])j=nxt[j];
//         if(a[i]==b[j+1])j++;
//         if(j==m){
//             ans++;
//             j=nxt[j];//允许重叠匹配
//         }
//     }
//     cout<<ans<<"\n";
// }
// 题意：求A中有多少个长度为m的连续子数组，与B对应位置相加后模k的结果全部相同。
// 思路：将相邻两个同余式相减消去未知常数，得到a[i+1]-a[i]≡b[i]-b[i+1] (mod k)。
// 对A正向差分，B反向差分，统一取模后用KMP求差分数组B在差分数组A中的出现次数。
// 时间复杂度O(n+m)，空间复杂度O(n+m)。