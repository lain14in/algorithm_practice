//https://www.luogu.com.cn/problem/P6242
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
struct E{
    ll sum,mx,smx,hmx;//区间和，最大值，次大值，历史最大值
    ll add1,add2;//最大值，非最大值增量
    ll his1,his2;//历史最大增量
    int cnt;
}tr[1<<20];
int n,m;
ll a[N];
void pushup(int p){
    E &u=tr[p],&l=tr[p<<1],&r=tr[p<<1|1];
    u.sum=l.sum+r.sum;
    u.hmx=max(l.hmx,r.hmx);
    u.mx=max(l.mx,r.mx);
    if(l.mx==r.mx){
        u.cnt=l.cnt+r.cnt;
        u.smx=max(l.smx,r.smx);
    }else if(l.mx>r.mx){
        u.cnt=l.cnt;
        u.smx=max(l.smx,r.mx);
    }else{
        u.cnt=r.cnt;
        u.smx=max(l.mx,r.smx);
    }
}
void build(int p,int l,int r){
    tr[p]=E{};
    if(l==r){
        tr[p].sum=tr[p].mx=tr[p].hmx=a[l];
        tr[p].smx=-INF;
        tr[p].cnt=1;
        return;
    }
    int mid=(l+r)>>1;
    build(p<<1,l,mid);
    build(p<<1|1,mid+1,r);
    pushup(p);
}
void addtag(int p,int len,ll k1,ll k2,ll h1,ll h2){
    E &u=tr[p];
    u.hmx=max(u.hmx,u.mx+h1);
    u.his1=max(u.his1,u.add1+h1);
    u.his2=max(u.his2,u.add2+h2);
    u.sum+=k1*u.cnt+k2*(len-u.cnt);
    u.mx+=k1;
    if(u.smx!=-INF)u.smx+=k2;
    u.add1+=k1;
    u.add2+=k2;
}
void pushdown(int p,int l,int r){
    E &u=tr[p];
    if(!u.add1&&!u.add2&&!u.his1&&!u.his2)return;
    int mid=(l+r)>>1;
    int ls=p<<1,rs=p<<1|1;
    ll mx=max(tr[ls].mx,tr[rs].mx);
    if(tr[ls].mx==mx)addtag(ls,mid-l+1,u.add1,u.add2,u.his1,u.his2);
    else addtag(ls,mid-l+1,u.add2,u.add2,u.his2,u.his2);
    if(tr[rs].mx==mx)addtag(rs,r-mid,u.add1,u.add2,u.his1,u.his2);
    else addtag(rs,r-mid,u.add2,u.add2,u.his2,u.his2);
    u.add1=u.add2=u.his1=u.his2=0;
}
void add(int p,int l,int r,int L,int R,ll k){
    if(L<=l&&r<=R){
        ll h=max(0LL,k);
        addtag(p,r-l+1,k,k,h,h);
        return;
    }
    pushdown(p,l,r);
    int mid=(l+r)>>1;
    if(L<=mid)add(p<<1,l,mid,L,R,k);
    if(R>mid)add(p<<1|1,mid+1,r,L,R,k);
    pushup(p);
}
void change(int p,int l,int r,int L,int R,ll v){
    if(tr[p].mx<=v)return;
    if(L<=l&&r<=R&&tr[p].smx<v){
        addtag(p,r-l+1,v-tr[p].mx,0,0,0);
        return;
    }
    pushdown(p,l,r);
    int mid=(l+r)>>1;
    if(L<=mid)change(p<<1,l,mid,L,R,v);
    if(R>mid)change(p<<1|1,mid+1,r,L,R,v);
    pushup(p);
}
ll query(int p,int l,int r,int L,int R,int op){
    if(L<=l&&r<=R){
        if(op==3)return tr[p].sum;
        if(op==4)return tr[p].mx;
        return tr[p].hmx;
    }
    pushdown(p,l,r);
    int mid=(l+r)>>1;
    // ll ans=(op==3?0:-INF);另一种累计的写法，不提前return的
    // if(L<=mid){
    //     ll x=query(p<<1,l,mid,L,R,op);
    //     if(op==3)ans+=x;
    //     else ans=max(ans,x);
    // }
    // if(R>mid){
    //     ll x=query(p<<1|1,mid+1,r,L,R,op);
    //     if(op==3)ans+=x;
    //     else ans=max(ans,x);
    // }
    // return ans;
    if(R<=mid)return query(p<<1,l,mid,L,R,op);
    if(L>mid)return query(p<<1|1,mid+1,r,L,R,op);
    ll x=query(p<<1,l,mid,L,R,op);
    ll y=query(p<<1|1,mid+1,r,L,R,op);
    if(op==3)return x+y;
    return max(x,y);
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i];
    build(1,1,n);
    while(m--){
        int op,l,r;cin>>op>>l>>r;
        if(op==1){
            ll k;cin>>k;
            add(1,1,n,l,r,k);
        }else if(op==2){
            ll v;cin>>v;
            change(1,1,n,l,r,v);
        }else cout<<query(1,1,n,l,r,op)<<'\n';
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