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
ll fac[N],invfac[N];
int dp[N][N];//长a+b的排列中，A赢a次、B赢b次、没有平局的方案数
ll qpow(ll a,ll b){
    ll r=1;
    while(b){
        if(b&1)r=r*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return r;
}
ll C(int n,int m){
    if(n<m||m<0)return 0;
    return fac[n]*invfac[m]%MOD*invfac[n-m]%MOD;
}
void init(){
    fac[0]=1;
    for(int i=1;i<N;++i)fac[i]=fac[i-1]*i%MOD;
    invfac[N-1]=qpow(fac[N-1],MOD-2);
    for(int i=N-1;i>=1;--i)invfac[i-1]=invfac[i]*i%MOD;
    dp[0][0]=1;
    for(int i=1;i<N;++i)
        for(int j=1;i+j<N;++j)
            dp[i][j]=((ll)i*dp[i][j-1]+(ll)j*dp[i-1][j]+(ll)(i+j-1)*dp[i-1][j-1])%MOD;
}
void solve(){
    int n,a,b;cin>>n>>a>>b;
    if(a+b>n){cout<<"0\n";return;}
    cout<<fac[n]*C(n,a+b)%MOD*dp[a][b]%MOD<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
/*
固定A的出牌顺序为1~n，只考虑B的排列，最后乘上n!。先从n个位置中选出a+b个非平局位置，删除平局位置后按相对大小重新编号。
定义dp[i][j]表示无平局时，A赢i次、B赢j次的排列方案数。考虑插入最大元素m=i+j，将排列看成若干个环，每对出牌看成一条边x->y。
将最大元素插入一条边，即把x->y变成x->m->y，由于m最大，拆分后双方各赢一次。
1.原来A赢，则A得分不变，B多赢一次，有i种插入位置，贡献i*dp[i][j-1]。
2.原来B赢，则B得分不变，A多赢一次，有j种插入位置，贡献j*dp[i-1][j]。
3.m与其他元素单独组成二元环，则双方各多赢一次，有i+j-1种配对方式，贡献(i+j-1)*dp[i-1][j-1]。
dp[0][0]=1
dp[i][j]=i*dp[i][j-1]+j*dp[i-1][j]+(i+j-1)*dp[i-1][j-1]
ans=fac[n]*C(n,a+b)*dp[a][b]
时间复杂度：预处理O(n^2)，单次查询O(1)。
空间复杂度：O(n^2)。
*/
/*
理解一：配对法
由于不能平局，最大数字m一定出现在(x,m)和(m,y)两组配对中，双方各赢一次。
删除两张m后，观察剩下的x和y的大小关系：
1.x>y，重新配对后A赢，B少一分，贡献i*dp[i][j-1]。
2.x<y，重新配对后B赢，A少一分，贡献j*dp[i-1][j]。
3.x=y，重新配对会产生平局，因此将x也一起删除，双方各少一分，贡献(i+j-1)*dp[i-1][j-1]。
由于x和y唯一确定，且大小关系只有这三种，因此分类不重不漏。

理解二：排列环分解
将每组出牌(x,y)看成一条有向边x->y。
由于每个数字在双方手中都恰好出现一次，每个点的入度和出度均为1，因此整个排列由若干个互不相交的环组成。
考虑最大数字m所在的环：
1.环长为1，m->m，产生平局，不合法。
2.环长为2，x->m->x，删除整个环，双方各少赢一次。
3.环长大于2，x->m->y，删除m后连接x->y，根据x>y或x<y，其中一方少赢一次。
因此反过来构造时，最大元素只能与其他元素组成二元环，或者插入已有环的一条边中。

核心技巧：排列计数DP中，尝试逆向删除最大元素，观察如何转化为规模更小的同类问题。
*/