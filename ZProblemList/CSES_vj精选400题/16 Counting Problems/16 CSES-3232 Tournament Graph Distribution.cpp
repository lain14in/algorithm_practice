//任意两个不同强连通分量之间，所有边的方向一定完全相同 ，所以竞赛图可以唯一地拆分成若干个有先后顺序的强连通分量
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
ll C[N][N],dp[N][N];//dp[i][j]表示i个节点恰好有j个强连通分量的竞赛图数量
ll qpow(ll a,ll b){
    ll r=1;
    while(b){
        if(b&1)r=r*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return r;
}
void init(){
    for(int i=0;i<N;++i){
        C[i][0]=C[i][i]=1;
        for(int j=1;j<i;++j)
            C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;
    }
}
void solve(){
    int n;cin>>n;
    for(int i=1;i<=n;++i){//枚举节点数量
        dp[i][1]=qpow(2,i*(i-1)/2);//所有竞赛图数量
        for(int j=2;j<=i;++j){//枚举强连通分量数量
            for(int x=1;x<=i-j+1;++x){//枚举第一个强连通分量大小
                ll t=C[i][x]*dp[x][1]%MOD;
                dp[i][j]=(dp[i][j]+t*dp[i-x][j-1])%MOD;
            }
            dp[i][1]=(dp[i][1]-dp[i][j]+MOD)%MOD;//总方案减去非强连通的方案
        }
    }
    for(int i=1;i<=n;++i)cout<<dp[n][i]<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int T=1;
    // cin>>T;
    while(T--){
        solve();
    }
    return 0;
}