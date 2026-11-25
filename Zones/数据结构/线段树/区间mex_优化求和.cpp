//https://atcoder.jp/contests/abc470/tasks/abc470_g
//线段树区间mex
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=3e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
int n,a[N],f[N],nxt[N],last[N];//a是原数组，f是前缀mex，nxt是同值的下一个位置，last用于预处理nxt
ll tr[N<<2];//tr[p]是节点p所管区间内的mex之和
int mx[N<<2],tag[N<<2];//mx[p]是区间最大mex，tag[p]是还没传给孩子的赋值
bool vis[N];//vis[x]表示初始化前缀mex时，x是否已经出现
void pushup(int p){
    tr[p]=tr[p<<1]+tr[p<<1|1];
    mx[p]=max(mx[p<<1],mx[p<<1|1]);
}
void build(int p,int l,int r){
    tag[p]=-1;
    if(l==r){
        tr[p]=mx[p]=f[l];//初始左端点固定为1，所以叶子的值是mex(a[1..l])
        return;
    }
    int mid=(l+r)>>1;
    build(p<<1,l,mid);
    build(p<<1|1,mid+1,r);
    pushup(p);
}
void settag(int p,int l,int r,int x){//把节点p管的整段[l,r]赋值成x
    tag[p]=mx[p]=x;
    tr[p]=(ll)(r-l+1)*x;
}
void pushdown(int p,int l,int r){
    if(tag[p]!=-1){
        int mid=(l+r)>>1;
        settag(p<<1,l,mid,tag[p]);
        settag(p<<1|1,mid+1,r,tag[p]);
        tag[p]=-1;
    }
}
void update(int p,int l,int r,int L,int R,int x){
    if(L<=l&&r<=R){
        settag(p,l,r,x);
        return;
    }
    pushdown(p,l,r);
    int mid=(l+r)>>1;
    if(L<=mid)update(p<<1,l,mid,L,R,x);
    if(R>mid)update(p<<1|1,mid+1,r,L,R,x);
    pushup(p);
}
int first(int p,int l,int r,int x){//在节点p的区间内，找第一个mex大于x的位置
    if(mx[p]<=x)return n+1;//连最大值都不超过x，说明这一段找不到
    if(l==r)return l;//走到叶子，且这个位置的mex大于x
    pushdown(p,l,r);//检查孩子的mx之前，先把待下传的赋值传下去
    int mid=(l+r)>>1;
    if(mx[p<<1]>x)return first(p<<1,l,mid,x);//左边有符合条件的位置，优先向左找
    return first(p<<1|1,mid+1,r,x);//左边没有，符合条件的位置一定在右边
}
void solve(){
    cin>>n;
    int mex=0;
    for(int i=1;i<=n;++i){
        cin>>a[i];
        vis[a[i]]=1;
        while(vis[mex])++mex;
        f[i]=mex;//保存mex(a[1..i])，用来建树
    }
    for(int i=n;i>=1;--i){//从右往左，才能知道当前位置右边最近的同值位置
        nxt[i]=last[a[i]]?last[a[i]]:n+1;//右边有同值就记它的位置，否则记n+1
        last[a[i]]=i;//以后再往左扫，i就是目前最近的同值位置
    }
    build(1,1,n);
    ll ans=0;
    for(int l=1;l<=n;++l){
        ans+=tr[1];//先统计所有以l开头的区间，已扫过的右端点贡献为0
        int x=a[l];//接下来删掉a[l]，把左端点移到l+1
        int L=first(1,1,n,x),R=nxt[l]-1;//L是第一个旧mex>x的位置，R是删掉后x会消失的最远右端点
        if(L<=R)update(1,1,n,L,R,x);//在此之间的mex会改变
    }
    cout<<ans<<'\n';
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