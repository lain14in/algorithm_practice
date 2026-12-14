//https://www.luogu.com.cn/problem/P3834
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int cnt,a[N],b[N],root[N];
struct{
    int l,r,sum;
}tr[N<<5];
// int build(int pl,int pr){//初始化一颗空树，实际没必要
//     int rt=++cnt;
//     tr[rt].sum=0;
//     int mid=(pl+pr)>>1;
//     if(pl<pr){
//         tr[rt].l=build(pl,mid);
//         tr[rt].r=build(mid+1,pr);
//     }
//     return rt;
// }
int update(int pre,int pl,int pr,int x){
    int rt=++cnt;
    tr[rt].l=tr[pre].l;
    tr[rt].r=tr[pre].r;
    tr[rt].sum=tr[pre].sum+1;
    int mid=(pl+pr)>>1;
    if(pl<pr){
        if(x<=mid)tr[rt].l=update(tr[pre].l,pl,mid,x);
        else tr[rt].r=update(tr[pre].r,mid+1,pr,x);
    }
    return rt;
}
int query(int u,int v,int pl,int pr,int k){
    if(pl==pr)return pl;
    int x=tr[tr[v].l].sum-tr[tr[u].l].sum;
    int mid=(pl+pr)>>1;
    if(x>=k)return query(tr[u].l,tr[v].l,pl,mid,k);
    else return query(tr[u].r,tr[v].r,mid+1,pr,k-x);
}
void solve(){
    int n,m;cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i],b[i]=a[i];
    sort(b+1,b+n+1);
    int size=unique(b+1,b+n+1)-b-1;
    //root[0]=build(1,size);初始化空树，实际没必要
    for(int i=1;i<=n;++i){
        int x=lower_bound(b+1,b+size+1,a[i])-b;
        root[i]=update(root[i-1],1,size,x);
    }
    while(m--){
        int l,r,k;cin>>l>>r>>k;
        int t=query(root[l-1],root[r],1,size,k);
        cout<<b[t]<<'\n';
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