//Kitamasa：用固定系数的线性递推直接求第 n 项，不保存中间各项。
//每次调用时间 O(K^2 log n)，空间 O(K)。K 看最远往前用了几项，如 f[n]=f[n-1]+f[n-6] 时 K=6。
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

//换题改下面3行，题目输入格式不同再改solve()
const int K=6,MOD=1000000007;//1.K为最远回溯距离，MOD为题目模数
ll w[K+1]={0,1,1,1,1,1,1};//2.w[j]是f[n-j]的系数，w[0]占位，缺项填0
ll dp[K]={1,1,2,4,8,16};//3.依次填f[0]到f[K-1]，可以先用普通DP算出来
//系数和初值都用(x%MOD+MOD)%MOD化到[0,MOD)，负数也一样
//例：f[n]=2*f[n-1]-f[n-3]，初值为1,3,5
//则K=3，w={0,2,0,MOD-1}，dp={1,3,5}

//---------------------------固定模板---------------------------
vector<ll>mul(const vector<ll>&a,const vector<ll>&b){
    vector<ll>c(2*K-1);//c[i]为x^i的系数，乘积最高2K-2次
    for(int i=0;i<K;++i)
        for(int j=0;j<K;++j)
            c[i+j]=(c[i+j]+a[i]*b[j])%MOD;//多项式乘法，合并同类项
    for(int i=2*K-2;i>=K;--i)//倒序降次，新产生的高次项还要继续处理
        for(int j=1;j<=K;++j)
            c[i-j]=(c[i-j]+c[i]*w[j])%MOD;//用递推关系替换x^i
    c.resize(K);//保留余式的K个系数
    return c;
}
ll Kitamasa(ll n){//求f[n]，n从0开始
    if(n<K)return dp[n];
    vector<ll>a(K),r(K);
    r[0]=1;//答案初始化为常数多项式1
    if(K==1)a[0]=w[1];//一阶递推中x等价于w[1]
    else a[1]=1;//底数为x
    while(n){//多项式快速幂求x^n mod P(x)
        if(n&1)r=mul(r,a);
        n>>=1;
        if(n)a=mul(a,a);
    }
    ll ans=0;
    for(int i=0;i<K;++i)
        ans=(ans+r[i]*dp[i])%MOD;//余式系数与初始状态做内积
    return ans;
}
//---------------------------固定模板结束---------------------------
void solve(){
    ll n;cin>>n;
    cout<<Kitamasa(n)<<'\n';//若dp[0]存的是题目的第1项，求第n项传n-1
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}
/*
适用：n很大，K较小，f[n]=Σw[j]*f[n-j]，j从1到K，系数不随n变化。
1.将递推移项，得到特征多项式P(x)=x^K-Σw[j]*x^(K-j)。
2.设A为递推的转移矩阵，由Cayley-Hamilton定理得P(A)=0。
3.带余除法x^n=Q(x)P(x)+R(x)，代入A得A^n=R(A)。
4.用快速幂求R(x)，每次乘完按x^i≡Σw[j]*x^(i-j) (mod P(x))降次。
5.余式系数r[i]就是A^n在基底I,A,...,A^(K-1)下的坐标。
6.将A^n=Σr[i]*A^i作用在初始状态向量(f[0],...,f[K-1])上，
  取第一维得f[n]=Σr[i]*f[i]，i从0到K-1。
单次多项式乘法和降次均为O(K^2)，总时间O(K^2 log n)，辅助空间O(K)。
*/
