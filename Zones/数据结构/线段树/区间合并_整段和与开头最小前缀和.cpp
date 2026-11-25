//https://atcoder.jp/contests/abc473/tasks/abc473_f
//区间合并相邻两段的整段和sum、从这段开头算起的最小前缀和mn
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
int sum[N<<2],mn[N<<2];//sum[p]是节点p的区间和，mn[p]是该区间从自己左端开始的最小前缀和
string s;
void setval(int p,char c){//设置一个叶子节点，叶子只对应一个字符
    sum[p]=c=='A'?1:-1;
    mn[p]=min(0,sum[p]);//单字符区间的前缀有空前缀和整个字符，取两者的最小值
}
void pushup(int p){
    sum[p]=sum[p<<1]+sum[p<<1|1];
    mn[p]=min(mn[p<<1],sum[p<<1]+mn[p<<1|1]);//前缀只取左边，或取完整左边再接右边的前缀
}
void build(int p,int l,int r){
    if(l==r){
        setval(p,s[l]);
        return;
    }
    int mid=(l+r)>>1;
    build(p<<1,l,mid);
    build(p<<1|1,mid+1,r);
    pushup(p);
}
void update(int p,int l,int r,int i,char c){//在节点p管的[l,r]内，把第i个字符改成c
    if(l==r){
        setval(p,c);
        return;
    }
    int mid=(l+r)>>1;
    if(i<=mid)update(p<<1,l,mid,i,c);
    else update(p<<1|1,mid+1,r,i,c);
    pushup(p);
}
pii query(int p,int l,int r,int L,int R){//当前节点管[l,r]，查询目标是[L,R]，返回两者交集的信息
    if(L<=l&&r<=R)return {sum[p],mn[p]};
    int mid=(l+r)>>1;
    pii a={0,0},b={0,0};
    if(L<=mid)a=query(p<<1,l,mid,L,R);//两个if都执行
    if(R>mid)b=query(p<<1|1,mid+1,r,L,R);
    // 能提前return，先判断了整个查询都在一边
    // if(R<=mid)return query(p<<1,l,mid,L,R);
    // if(L>mid)return query(p<<1|1,mid+1,r,L,R);
    // pii a=query(p<<1,l,mid,L,R);
    // pii b=query(p<<1|1,mid+1,r,L,R);
    return {a.first+b.first,min(a.second,a.first+b.second)};//first是区间和，second是最小前缀和，按先左后右合并
}
void solve(){
    int n,q;cin>>n>>s>>q;
    s=" "+s;
    build(1,1,n);
    while(q--){
        int op;cin>>op;
        if(op==1){
            int i;char c;cin>>i>>c;
            update(1,1,n,i,c);
        }else{
            int l,r;cin>>l>>r;
            cout<<(query(1,1,n,l,r).second>=0?"Yes\n":"No\n");
        }
    }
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
这题重点考把插入构造转化为前缀和非负的判定，再用线段树维护区间最小前缀和。
把 A 记为 +1、`B` 记为 -1，能拼出的串恰好是每个前缀和都非负的串。单次询问本来可以从 l 扫到 r 找最低点，
但题目还会修改字符，于是考虑能否把两段的结果直接拼起来：拼接后的最低点，要么出现在左段，要么出现在右段，
而走到右段时已经累积了整个左段的和。因此每个节点只需存 sum 和 mn，合并时用 mn=min(左.mn,左.sum+右.mn)。
代码改单点后向上更新，查询时按从左到右的顺序合并，最后判断 mn>=0，每次操作都是 \(O(\log n)\)。
*/