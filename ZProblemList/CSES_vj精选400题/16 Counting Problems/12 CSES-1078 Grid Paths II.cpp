//https://vjudge.net/problem/CSES-1078#author=translator:1281309:zh
//组合数学+容斥思想+关键点dp  O(n+m^2)
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e6+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll fac[N],invfac[N];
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
    fac[0]=1;
    for(int i=1;i<N;++i)fac[i]=fac[i-1]*i%MOD;
    invfac[N-1]=qpow(fac[N-1],MOD-2);
    for(int i=N-1;i>=1;--i)
        invfac[i-1]=invfac[i]*i%MOD;
}
ll C(int n,int m){
    if(n<m||m<0)return 0;
    return fac[n]*invfac[m]%MOD*invfac[n-m]%MOD;
}
ll cal(pii a,pii b){//忽略障碍，a->b路径数量
    int x=b.first-a.first,y=b.second-a.second;
    if(x<0||y<0)return 0;
    return C(x+y,x);
}
void solve(){
    int n,m;cin>>n>>m;
    vector<pii>p(m+2);
    vector<ll>dp(m+2);//dp[i]：从起点(1,1)走到关键点p[i]，途中没有经过其他障碍物的路径数量
    for(int i=1;i<=m;++i)cin>>p[i].first>>p[i].second;
    p[++m]={n,n};//算入终点
    sort(p.begin()+1,p.end());
    for(int i=1;i<=m;++i){
        dp[i]=cal({1,1},p[i]);//忽略障碍的总路径数量
        for(int j=1;j<i;++j)//枚举第一个经过的障碍
            dp[i]=(dp[i]-(dp[j]*cal(p[j],p[i]))%MOD+MOD)%MOD;
    }
    cout<<dp[m];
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
//--------------------------------朴素写法------------------------------------------
//自顶向下：dfs+记忆化---------------------------------------------------------------
//时间O(n^2)空间O(n^2)
// const int N=10000+5,mod=1e9+7;//根据空间限制来开N大小
// int n,m,dp[N][N];
// bool vis[N][N];//是否为障碍物
// int dfs(int x,int y){
//     if(x>n||y>n||vis[x][y])return 0;//越界或者障碍物
//     if(x==n&&y==n)return 1;//成功到达终点
//     if(dp[x][y]!=-1)return dp[x][y];//已经计算过
//     return dp[x][y]=(dfs(x+1,y)+dfs(x,y+1))%mod;
// }
// void solve(){
//     cin>>n>>m;
//     memset(dp,-1,sizeof(dp));//-1表示尚未计算
//     for(int i=1;i<=m;++i){
//         int x,y;cin>>x>>y;
//         vis[x][y]=1;
//     }
//     cout<<dfs(1,1);
// }


//自底向上：普通网格dp--------------------------------------------------------------
//时间O(n^2)空间O(n^2)
// const int N=10000+5,mod=1e9+7;
// int dp[N][N];
// bool vis[N][N];
// void solve(){
//     int n,m;cin>>n>>m;
//     for(int i=1;i<=m;++i){
//         int x,y;cin>>x>>y;
//         vis[x][y]=1;
//     }
//     dp[1][1]=!vis[1][1];//起点初始化
//     for(int i=1;i<=n;++i)
//         for(int j=1;j<=n;++j){
//             if(i==1&&j==1)continue;//跳过起点
//             if(vis[i][j])continue;//障碍物不能走
//             dp[i][j]=(dp[i-1][j]+dp[i][j-1])%mod;
//         }
//     cout<<dp[n][n];
// }