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

void solve(){
    int n,k;cin>>n>>k;
    if(k>2*n-1){cout<<0;return;}//k比对角线还多
    vector<int>a[2];//黑白对角线长度
    for(int i=1;i<=n;++i){//奇偶两条对角线从小到大设置长度
        a[i&1].push_back(i);
        if(i<n)a[i&1].push_back(i);
    }
    vector<vector<ll>>dp(2,vector<ll>(k+1));
    for(int i=0;i<2;++i){//枚举黑/白颜色
        dp[i][0]=1;//不放是1种
        for(int len:a[i]){//短到长枚举对角线
            for(int j=min(k,len);j>=1;--j)//倒序枚举放置数量
                dp[i][j]=(dp[i][j]+dp[i][j-1]*(len-j+1))%MOD;
        }
    }
    ll ans=0;
    for(int i=0;i<=k;++i)ans=(ans+dp[0][i]*dp[1][k-i])%MOD;//枚举第一种颜色放置数量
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