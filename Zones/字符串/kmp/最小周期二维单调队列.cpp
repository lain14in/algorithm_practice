//https://ac.nowcoder.com/acm/problem/16638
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
int n,m,nxt[N];
int a[N],b[N],que[N];//b每一行经过横向单调队列处理后的区间最大值;que模拟单调队列，存储候选元素的列下标
char s[N];
int id(int i,int j){return (i-1)*m+j;}//(i,j)的位置
bool row(int x,int y){//两行是否相同
    for(int j=1;j<=m;++j)
        if(s[id(x,j)]!=s[id(y,j)])return 0;
    return 1;
}
bool col(int x,int y){//两列是否相同
    for(int i=1;i<=n;++i)
        if(s[id(i,x)]!=s[id(i,y)])return 0;
    return 1;
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n*m;++i)cin>>s[i];
    for(int i=1;i<=n*m;++i)cin>>a[i];
    for(int i=2,j=0;i<=n;++i){
        while(j&&!row(i,j+1))j=nxt[j];
        if(row(i,j+1))++j;
        nxt[i]=j;
    }
    int p=n-nxt[n];//竖直最小周期 Border性质：最小周期=字符串长度n-最长真Border长度nxt[n]
    for(int i=2,j=0;i<=m;++i){
        while(j&&!col(i,j+1))j=nxt[j];
        if(col(i,j+1))++j;
        nxt[i]=j;
    }
    int q=m-nxt[m];//水平最小周期
    for(int i=1;i<=n;++i){//横向单调队列，维护长度为q的区间最大值
        int l=1,r=0;
        for(int j=1;j<=m;++j){
            while(l<=r&&que[l]<=j-q)++l;//队首删除离开窗口的元素
            while(l<=r&&a[id(i,que[r])]<=a[id(i,j)])--r;//队尾删除不大于当前值的元素
            que[++r]=j;//当前元素下标入队
            if(j>=q)b[id(i,j)]=a[id(i,que[l])];//窗口达到q,队首就是最大值
        }
    }
    int ans=INT_MAX;
    for(int j=q;j<=m;++j){//纵向，维护p
        int l=1,r=0;
        for(int i=1;i<=n;++i){
            while(l<=r&&que[l]<=i-p)++l;
            while(l<=r&&b[id(que[r],j)]<=b[id(i,j)])--r;
            que[++r]=i;
            if(i>=p)ans=min(ans,b[id(que[l],j)]);
        }
    }
    cout<<(ll)ans*(p+1)*(q+1)<<'\n';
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
// 题意：选取一个子矩阵，使其无限平铺后能包含原矩阵，最小化(高+1)*(宽+1)*子矩阵最大权值。
// 思路：将每行、每列分别视作一个字符，利用KMP求竖直和水平最小周期p=n-nxt[n],q=m-nxt[m]。
// 由于扩大子矩阵不会使代价减小，只需枚举所有p*q的子矩阵。
// 先横向单调队列维护长度为q的区间最大值，再纵向维护长度为p的区间最大值，取所有最大值的最小值。
// 时间复杂度O(nm)，空间复杂度O(nm)。