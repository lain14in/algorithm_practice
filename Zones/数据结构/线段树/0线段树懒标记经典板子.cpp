//https://www.luogu.com.cn/problem/P3372
//线段树 懒标记+区间加区间查 经典板子
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
ll a[N],tr[N<<2],tag[N<<2];
void pushup(ll p){
    tr[p]=tr[p<<1]+tr[p<<1|1];
}
void build(ll p,ll l,ll r){
    tag[p]=0;
    if(l==r){tr[p]=a[l];return;}
    ll mid=(l+r)>>1;
    build(p<<1,l,mid);
    build(p<<1|1,mid+1,r);
    pushup(p);
}
void addtag(ll p,ll l,ll r,ll d){
    tag[p]+=d;
    tr[p]+=(r-l+1)*d;
}
void pushdown(ll p,ll l,ll r){
    if(tag[p]){
        ll mid=(l+r)>>1;
        addtag(p<<1,l,mid,tag[p]);
        addtag(p<<1|1,mid+1,r,tag[p]);
        tag[p]=0;
    }
}
void update(ll p,ll l,ll r,ll L,ll R,ll d){
    if(L<=l&&r<=R){
        addtag(p,l,r,d);
        return;
    }
    pushdown(p,l,r);
    ll mid=(l+r)>>1;
    if(L<=mid)update(p<<1,l,mid,L,R,d);
    if(R>mid)update(p<<1|1,mid+1,r,L,R,d);
    pushup(p);
}
ll query(ll p,ll l,ll r,ll L,ll R){
    if(L<=l&&r<=R)return tr[p];
    pushdown(p,l,r);
    ll res=0,mid=(l+r)>>1;
    if(L<=mid)res+=query(p<<1,l,mid,L,R);
    if(R>mid)res+=query(p<<1|1,mid+1,r,L,R);
    return res;
}
void solve(){
    ll n,m;cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i];
    build(1,1,n);
    while(m--){
        ll q,L,R,d;cin>>q;
        if(q==1){
            cin>>L>>R>>d;
            update(1,1,n,L,R,d);
        }else{
            cin>>L>>R;
            cout<<query(1,1,n,L,R)<<'\n';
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