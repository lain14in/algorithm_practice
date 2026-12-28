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
//dp[i][j]表示以(i,j)为右下角不包含字母x的最大正方形边长
//mx[i][j]表示以(i,j)为右下角的最大非法正方形边长
void solve(){
    int n,k;cin>>n>>k;
    vector<vector<char>>c(n+1,vector<char>(n+1));
    //换成 int 后，在相同大小的 CPU 缓存中可以容纳两倍的状态，数组读写的数据量也随之减少。
    vector<vector<int>>dp(n+1,vector<int>(n+1)),mx(n+1,vector<int>(n+1));//2.34*10^8操作很大，int才够时间复杂度
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)cin>>c[i][j];
    for(int x=0;x<k;++x){//枚举缺少的字母，求最大的至少缺少一种字母的正方形
        for(int i=1;i<=n;++i)
            for(int j=1;j<=n;++j){
                if(c[i][j]=='A'+x)dp[i][j]=0;
                else dp[i][j]=min({dp[i-1][j],dp[i][j-1],dp[i-1][j-1]})+1;
                mx[i][j]=max(mx[i][j],dp[i][j]);
            }
    }
    ll ans=0;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)ans+=min(i,j)-mx[i][j];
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