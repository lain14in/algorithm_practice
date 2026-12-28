#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=3000+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int l[N],r[N];
ll dp[N],s[N],d[N];
void solve(){
    ll n,m,k;cin>>n>>m>>k;
    for(int i=1;i<=m;++i)cin>>l[i]>>r[i];
    dp[1]=1;
    for(int i=1;i<=k;++i){//第i次移动
        for(int j=1;j<=n;++j)s[j]=(s[j-1]+dp[j])%MOD;//上一轮方案数前缀和
        memset(d,0,sizeof(d));
        for(int j=1;j<=m;++j){//第j台电梯
            ll v=(s[r[j]]-s[l[j]-1]+MOD)%MOD;//能乘坐该电梯的总方案数
            d[l[j]]+=v;//差分，最底层开始增加贡献v
            d[r[j]+1]-=v;//最高层的下一层取消加贡献
        }
        for(int j=1;j<=n;++j){//每个楼层
            d[j]=(d[j]+d[j-1]+m*MOD)%MOD;//还原差分数组
            dp[j]=d[j];//更新dp 
        }
    }
    cout<<dp[n];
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
//朴素暴力dp：
//dp[i][j]:移动i次之后到达j层的方案数
// for(int i=1;i<=k;++i)//枚举第i次移动
//     for(int j=1;j<=m;++j)//枚举乘坐第j台电梯
//         for(int x=l[j];x<=r[j];++x)//枚举上电梯的楼层
//             for(int y=l[j];y<=r[j];++y)//枚举下电梯的楼层
//                 dp[i][y]=(dp[i][y]+dp[i-1][x])%MOD;
//第一步，前缀和优化掉枚举起点 x 的循环。
//由于每个终点获得的贡献都是所有起点的方案数之和，可以直接用前缀和求出。
//第二步，差分优化掉枚举终点 y 的循环。
//由于每个终点增加的贡献都是相同的 val，所以直接差分修改整个区间。