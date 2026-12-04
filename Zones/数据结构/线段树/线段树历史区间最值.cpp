//https://vjudge.net/problem/HDU-5306
//区间取min、区间求和、区间最大值查询
//利用严格次大值判断能否批量修改最大值，从而避免逐个修改元素
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
ll sum[N<<2],ma[N<<2],se[N<<2],num[N<<2];
void pushup(int p){
    sum[p]=sum[p<<1]+sum[p<<1|1];
    ma[p]=max(ma[p<<1],ma[p<<1|1]);
    if(ma[p<<1]==ma[p<<1|1]){
        se[p]=max(se[p<<1],se[p<<1|1]);
        num[p]=num[p<<1]+num[p<<1|1];
    }else{
        se[p]=max({se[p<<1],se[p<<1|1],min(ma[p<<1],ma[p<<1|1])});
        num[p]=ma[p<<1]>ma[p<<1|1]?num[p<<1]:num[p<<1|1];
    }
}
void addtag(int p,int x){
    if(x>=ma[p])return;
    sum[p]-=num[p]*(ma[p]-x);
    ma[p]=x;
}
void pushdown(int p){
    addtag(p<<1,ma[p]);
    addtag(p<<1|1,ma[p]);
}
void build(int p,int l,int r){
    if(l==r){
        cin>>sum[p];
        ma[p]=sum[p],se[p]=-1,num[p]=1;
        return;
    }
    ll mid=(l+r)>>1;
    build(p<<1,l,mid);
    build(p<<1|1,mid+1,r);
    pushup(p);
}
void update(int p,int l,int r,int L,int R,int x){
    if(x>=ma[p])return;
    if(L<=l&&r<=R&&se[p]<x){addtag(p,x);return;}
    pushdown(p);
    ll mid=(l+r)>>1;
    if(L<=mid)update(p<<1,l,mid,L,R,x);
    if(R>mid)update(p<<1|1,mid+1,r,L,R,x);
    pushup(p);
}
ll queryMax(int p,int l,int r,int L,int R){
    if(L<=l&&r<=R){return ma[p];}
    pushdown(p);
    ll mid=(l+r)>>1,res=0;
    if(L<=mid)res=queryMax(p<<1,l,mid,L,R);
    if(R>mid)res=max(res,queryMax(p<<1|1,mid+1,r,L,R));
    return res;
}
ll querySum(int p,int l,int r,int L,int R){
    if(L<=l&&r<=R){return sum[p];}
    pushdown(p);
    ll mid=(l+r)>>1,res=0;
    if(L<=mid)res+=querySum(p<<1,l,mid,L,R);
    if(R>mid)res+=querySum(p<<1|1,mid+1,r,L,R);
    return res;
}
void solve(){
    int n,m;cin>>n>>m;
    build(1,1,n);
    while(m--){
        int q,L,R,x;cin>>q>>L>>R;
        if(q==0){cin>>x;update(1,1,n,L,R,x);}
        else if(q==1)cout<<queryMax(1,1,n,L,R)<<'\n';
        else if(q==2)cout<<querySum(1,1,n,L,R)<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
/*
执行 \(a_i\leftarrow\min(a_i,x)\) 时，若 \(x\ge ma\)，直接返回；
若 \(se<x<ma\) 且区间被完整覆盖，则只有最大值元素发生变化，
直接更新 sum-=num*(ma-x),ma=x；
否则继续递归。下传时直接利用父节点的 ma 限制子节点最大值，无需额外的懒标记数组。
总时间复杂度为 \(O((n+m)\log n)\)。
*/