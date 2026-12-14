//https://www.luogu.com.cn/problem/P12037
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll a[N];
db f(db x){//化为真分式的函数
    return (a[0]+a[1]*x)/(1.L+x*x);
}
void solve(){
    int n;cin>>n;
    for(int i=0;i<=n;++i)cin>>a[i];
    db ans=0;
    for(int i=n;i>=2;--i){//降阶为真分式积分处理
        ans+=(db)a[i]/(i-1);
        a[i-2]-=a[i];//降阶后的系数
    }
    int m=4096;//复化辛普森公式
    db h=1.L/m,s=f(0)+f(1);
    for(int i=1;i<2*m;++i)
        s+=(i&1?4:2)*f(i*h/2);
    ans+=s*h/6;
    cout<<fixed<<setprecision(15)<<ans<<'\n';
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
/*
加法的精度误差处理：
Kahan补偿求和，用于减少浮点数连续相加时的舍入误差
累加次数多、数值大小差异大、正负项相消或精度要求高时，更值得使用。它只能减轻求和的舍入误差

void add(db &s,db &c,db x){//将x加入s，c记录舍入误差补偿
    db y=x-c,t=s+y;//先修正待加入的数，再计算新的和
    c=(t-s)-y;//估计本次加法产生的舍入误差
    s=t;//更新累加结果
}

把普通的：
db ans=0;
for(int i=0;i<n;++i)ans+=v[i];
转换为：
db ans=0,c=0;//c初始0开始，过程当中不清0
for(int i=0;i<n;++i)add(ans,c,v[i]);
*/