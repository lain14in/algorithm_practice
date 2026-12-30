#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e3+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int a[N],b[N],dp[N][N];//dp[i][j]表示a前i个元素与b前j个元素的最长公共子序列长度
void solve(){
    int n,m;cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<=m;++i)cin>>b[i];
    for(int i=1;i<=n;++i)
        for(int j=1;j<=m;++j){
            if(a[i]==b[j])dp[i][j]=dp[i-1][j-1]+1;
            else dp[i][j]=max(dp[i-1][j],dp[i][j-1]);
        }
    cout<<dp[n][m]<<'\n';
    int i=n,j=m;
    vector<int>ans;
    while(i&&j){
        if(a[i]==b[j]){
            ans.push_back(a[i]);
            --i,--j;
        }else if(dp[i-1][j]>dp[i][j-1])--i;
        else --j;
    }
    reverse(ans.begin(),ans.end());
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