#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=500+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int c[N][N],a[N],s[N];
//c[i][j]：第i行第j列的字母对应的二进制掩码
//a[j]：当前上下边界[u,d]内，第j列出现的所有字母集合
//s[j]：从第j列到第p列的字母并集，即后缀OR
void solve(){ 
    int n,k;cin>>n>>k;
    int S=(1<<k)-1;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j){
            char ch;cin>>ch;
            c[i][j]=1<<(ch-'A');//二进制位权值
        }
    ll ans=0;
    for(int u=1;u<=n;++u){
        memset(a,0,sizeof(a));
        for(int d=u;d<=n;++d){
            for(int j=1;j<=n;++j)a[j]|=c[d][j];//加入新的一行，二维矩阵压缩至一维
            int l=1,p=0,sum=0;//l左边界,p后缀OR的右端点,sum是[p+1,r]字母并集
            for(int r=1;r<=n;++r){
                sum|=a[r];//并入最右侧元素
                while(l<=r){//收缩左边界
                    int now=sum;
                    if(l<=p)now|=s[l];//合并左右部分
                    if(now!=S)break;//字母未集齐，继续扩大右边界
                    ans+=n-r+1;//已经集齐所以右侧都合法，全部加起来
                    if(l>p){//后缀OR的删除处理
                        p=r;
                        s[p]=a[p];
                        for(int j=p-1;j>=l;--j)s[j]=s[j+1]|a[j];
                        sum=0;
                    }
                    ++l;
                }
            }
        }
    }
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