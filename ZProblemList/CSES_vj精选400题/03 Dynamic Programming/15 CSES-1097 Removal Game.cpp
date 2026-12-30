#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5000+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll a[N],dp[N][N];//dp[l][r]:区间[l,r]内(当前玩家得分-他的对手得分)的最大值,换人的时候要乘-1
void solve(){//维护双方的分差
    int n;cin>>n;
    ll sum=0;
    for(int i=1;i<=n;++i){
        cin>>a[i];
        sum+=a[i];
        dp[i][i]=a[i];
    }
    for(int len=2;len<=n;++len)
        for(int l=1;l+len-1<=n;++l){
            int r=l+len-1;
            dp[l][r]=max(a[l]-dp[l+1][r],a[r]-dp[l][r-1]);
        }
    cout<<(sum+dp[1][n])/2;//先手x后手y：x+y=sum,x-y=dp[1][n]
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
// ll a[N],s[N],dp[N][N];
// //s[i]：前i个数字的前缀和
// //dp[l][r]：面对区间[l,r]，当前行动者能够获得的最大分数
// void solve(){
//     int n;cin>>n;
//     for(int i=1;i<=n;++i){
//         cin>>a[i];
//         s[i]=s[i-1]+a[i];
//         dp[i][i]=a[i];//只有一个数字，当前行动者只能取走它
//     }
//     for(int len=2;len<=n;++len){//枚举区间长度
//         for(int l=1;l+len-1<=n;++l){//枚举左端点
//             int r=l+len-1;//确定右端点
//             ll sum=s[r]-s[l-1];//当前区间总分
//             dp[l][r]=sum-min(dp[l+1][r],dp[l][r-1]);
//             //取左端点，对方最多获得dp[l+1][r]
//             //取右端点，对方最多获得dp[l][r-1]
//             //总分固定，让对方获得的分数尽可能小
//         }
//     }
//     cout<<dp[1][n];//整个区间由先手开始取
// }