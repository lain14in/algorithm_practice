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
int dp[2][N];//dp[i][j]表示1~i的排列中恰好有j个逆序对的方案数,滚动数组只用2行
void solve(){
    int n,k;cin>>n>>k;
    dp[0][0]=1;
    for(int i=1;i<=n;++i){
        int u=i&1,v=u^1;//u当前行，v上一行
        dp[u][0]=1;
        for(int j=1;j<=min(k,i*(i-1)/2);++j){
            dp[u][j]=(dp[u][j-1]+dp[v][j])%MOD;
            if(j>=i)dp[u][j]=(dp[u][j]-dp[v][j-i]+MOD)%MOD;
        }
    }
    cout<<dp[n&1][k];//当前行n&1相当于i=n时候的u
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
/*
排列计数DP+插入最大元素+前缀和优化
考虑向长度为i-1的排列中插入最大元素i，原来数字之间的逆序对数量不变。
由于i最大，其右侧每个数字都会与它形成逆序对。
因此可以新增0~i-1个逆序对，每种新增数量恰好对应一个插入位置。

dp[i][j]表示1~i的排列中恰好有j个逆序对的方案数。
dp[i][j]=dp[i-1][j]+dp[i-1][j-1]+...+dp[i-1][j-i+1]

发现转移是上一行的连续区间求和，考虑前缀和优化。
比较相邻两个状态，右端加入一个，左端删除一个。
dp[i][j]=dp[i][j-1]+dp[i-1][j]-dp[i-1][j-i]
当j<i时无需减去最后一项。

时间复杂度O(nk)，滚动数组优化空间复杂度O(k+1)。
*/
/*
从已有j-1个逆序对的排列出发，将最大元素i向左移动一位，恰好增加一个逆序对。
继承dp[i][j-1]。
最大元素已经在最左边时无法左移，减去dp[i-1][j-i]。
最大元素在最右边的排列无法通过左移得到，补上dp[i-1][j]。
每个最大元素不在最右边的目标排列都可以通过右移一位唯一还原，因此不重不漏。

dp[i][j]=dp[i][j-1]+dp[i-1][j]-dp[i-1][j-i]
*/