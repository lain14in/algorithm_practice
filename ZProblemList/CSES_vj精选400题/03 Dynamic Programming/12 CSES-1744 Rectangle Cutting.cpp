#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=500+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int dp[N][N];//dp[i][j]:i×j矩形全部切成正方形的最少刀数
void solve(){
    int a,b;cin>>a>>b;
    for(int i=1;i<=a;++i)
        for(int j=1;j<=b;++j){
            if(i==j)continue;
            dp[i][j]=1e9;
            for(int k=1;k<=i/2;++k)dp[i][j]=min(dp[i][j],dp[k][j]+dp[i-k][j]+1);//横切
            for(int k=1;k<=j/2;++k)dp[i][j]=min(dp[i][j],dp[i][k]+dp[i][j-k]+1);//竖切
        }
    cout<<dp[a][b];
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