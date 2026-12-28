#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll dp[N];
void solve(){
    int n;cin>>n;
    dp[0]=1,dp[1]=1,dp[2]=2,dp[3]=4,dp[4]=8,dp[5]=16;
    for(int i=6;i<=n;++i)
        dp[i]=(dp[i-1]+dp[i-2]+dp[i-3]+dp[i-4]+dp[i-5]+dp[i-6])%MOD;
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
//还有更快的做法：
/*
矩阵快速幂优化常系数线性递推
1.dp[n]=dp[n-1]+dp[n-2]+...+dp[n-6]。
2.将连续6个DP状态组成列向量V，构造转移矩阵A，使V[n]=A*V[n-1]。
3.矩阵第一行负责递推求和，其余行负责将历史状态向下移动。
4.根据线性变换的复合，V[n]=A^n*V[0]。
5.初始向量V[0]=(1,0,0,0,0,0)^T，因此答案为(A^n)[0][0]。

转移矩阵：
    1 1 1 1 1 1
    1 0 0 0 0 0
    0 1 0 0 0 0
    0 0 1 0 0 0
    0 0 0 1 0 0
    0 0 0 0 1 0

适用：固定转移矩阵的线性DP、图上定长路径计数。
时间O(k^3logn)，空间O(k^2)，k为矩阵阶数。

#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=6,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

struct matrix{
    ll a[N][N]={};
    matrix operator*(const matrix &B)const{
        matrix C;
        for(int i=0;i<N;++i)
            for(int k=0;k<N;++k)
                for(int j=0;j<N;++j)
                    C.a[i][j]=(C.a[i][j]+a[i][k]*B.a[k][j])%MOD;
        return C;
    }
};

matrix Mqpow(matrix A,ll b){//矩阵快速幂
    matrix R;
    for(int i=0;i<N;++i)R.a[i][i]=1;//单位矩阵
    while(b){
        if(b&1)R=R*A;
        A=A*A;
        b>>=1;
    }
    return R;
}

void solve(){
    ll n;cin>>n;
    matrix A;
    for(int i=0;i<N;++i)A.a[0][i]=1;//第一行递推求和
    for(int i=1;i<N;++i)A.a[i][i-1]=1;//次对角线为1，历史状态下移
    cout<<Mqpow(A,n).a[0][0];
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
*/


/*
Kitamasa算法：多项式快速幂优化常系数线性递推
1.dp[n]=dp[n-1]+dp[n-2]+...+dp[n-6]。
2.构造特征多项式P(x)=x^6-x^5-x^4-x^3-x^2-x-1。
3.根据Cayley-Hamilton定理，转移矩阵A满足P(A)=0。
4.根据多项式带余除法x^n=Q(x)P(x)+R(x)，代入A得到A^n=R(A)。
5.利用多项式快速幂求x^n mod P(x)，每次乘法后进行降次。
6.降次关系：x^i≡x^(i-1)+...+x^(i-6) (mod P(x))。
7.设余式R(x)=c0+c1*x+...+c5*x^5，则A^n=c0*I+c1*A+...+c5*A^5。
8.两边乘初始向量V[0]，取第一维得到dp[n]=Σci*dp[i]。

高代角度：求A^n在基底{I,A,A^2,...,A^(k-1)}下的坐标，
再将坐标向量与初始DP状态向量做内积。
时间O(k^2logn)，空间O(k)，相比矩阵快速幂减少一维运算。k为最大的ci

#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=6,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

vector<ll>mul(const vector<ll>&a,const vector<ll>&b){
    vector<ll>c(2*N-1);//两个k-1次多项式相乘，最高2k-2次

    for(int i=0;i<N;++i)//多项式乘法
        for(int j=0;j<N;++j)
            c[i+j]=(c[i+j]+a[i]*b[j])%MOD;//x^i*x^j=x^(i+j)

    for(int i=2*N-2;i>=N;--i)//从高次向低次降次
        for(int j=1;j<=N;++j)
            c[i-j]=(c[i-j]+c[i])%MOD;//将当前项系数分配给前6项

    c.resize(N);//只保留0~5次项，即余式
    return c;
}

vector<ll>qpow(ll n){//多项式快速幂求x^n mod P(x)
    vector<ll>a(N),r(N);
    a[1]=1;//底数为多项式x
    r[0]=1;//初始答案为多项式1
    while(n){
        if(n&1)r=mul(r,a);
        a=mul(a,a);
        n>>=1;
    }
    return r;//返回余式系数
}

void solve(){
    ll n;cin>>n;
    ll dp[N]={1,1,2,4,8,16};//初始DP状态
    vector<ll>r=qpow(n);//求线性组合系数

    ll ans=0;
    for(int i=0;i<N;++i)
        ans=(ans+r[i]*dp[i])%MOD;//系数向量与初始状态做内积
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
*/

//----------------------------------------Kitamasa模板-------------------------------------------------
/*
const int N=6,MOD=1e9+7;//修改1：递推阶数、模数
ll w[N+1]={0,1,1,1,1,1,1};//修改2：递推系数，下标从1开始
ll dp[N]={1,1,2,4,8,16};//修改3：初始状态，下标从0开始

//----------------以下为固定模板----------------

vector<ll>mul(const vector<ll>&a,const vector<ll>&b){
    vector<ll>c(2*N-1);

    for(int i=0;i<N;++i)//多项式乘法
        for(int j=0;j<N;++j)
            c[i+j]=(c[i+j]+a[i]*b[j])%MOD;

    for(int i=2*N-2;i>=N;--i)//多项式降次
        for(int j=1;j<=N;++j)
            c[i-j]=(c[i-j]+c[i]*w[j])%MOD;

    c.resize(N);
    return c;
}

vector<ll>qpow(ll n){//多项式快速幂
    vector<ll>a(N),r(N);
    if(N==1)a[0]=w[1];//特判一阶递推
    else a[1]=1;
    r[0]=1;
    while(n){
        if(n&1)r=mul(r,a);
        a=mul(a,a);
        n>>=1;
    }
    return r;
}

ll Kitamasa(ll n){
    vector<ll>r=qpow(n);
    ll ans=0;
    for(int i=0;i<N;++i)
        ans=(ans+r[i]*dp[i])%MOD;
    return ans;
}

//----------------以上为固定模板----------------

void solve(){
    ll n;cin>>n;
    cout<<Kitamasa(n);
}
*/