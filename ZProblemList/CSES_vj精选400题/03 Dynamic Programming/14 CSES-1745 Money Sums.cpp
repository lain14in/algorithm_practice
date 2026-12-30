#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
bool dp[N];//dp[j]表示能否恰好凑出金额j
void solve(){
    int n;cin>>n;
    int sum=0;
    dp[0]=1;
    for(int i=1;i<=n;++i){
        int x;cin>>x;
        sum+=x;//当前可以凑出的最大金额
        for(int j=sum;j>=x;--j)dp[j]|=dp[j-x];//选还是不选
    }
    vector<int>ans;
    for(int i=1;i<=sum;++i)
        if(dp[i])ans.push_back(i);
    cout<<ans.size()<<'\n';
    for(int x:ans)cout<<x<<' ';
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
//dfs记忆化：
// int n,a[105];
// bool vis[105][N];//处理完前i枚硬币，能否凑出sum
// void dfs(int i,int sum){
//     if(vis[i][sum])return;//记忆化剪枝
//     vis[i][sum]=1;
//     if(i==n)return;
//     dfs(i+1,sum);//不选
//     dfs(i+1,sum+a[i+1]);//选
// }
// void solve(){
//     cin>>n;
//     for(int i=1;i<=n;++i)cin>>a[i];
//     dfs(0,0);
//     vector<int>ans;
//     for(int i=1;i<N;++i)
//         if(vis[n][i])ans.push_back(i);
//     cout<<ans.size()<<'\n';
//     for(int x:ans)cout<<x<<' ';
// }