//https://www.luogu.com.cn/problem/P3384
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,m,r,mod;
//链式前向星---------------------------------------------
struct E{int to,nxt;}edge[N<<1];
int head[N],cnt;
void init(){
    for(int i=1;i<=n;++i)head[i]=-1;
}
void addedge(int u,int v){
    edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt++;
}
//线段树-------------------------------------------------
ll w[N],w_new[N];
ll tr[N<<2],tag[N<<2];
int ls(int x){return x<<1;}
int rs(int x){return x<<1|1;}
void addtag(int p,int pl,int pr,ll d){
    tag[p]=(tag[p]+d)%mod;
    tr[p]=(tr[p]+d*(pr-pl+1))%mod;
}
void pushup(int p){tr[p]=(tr[ls(p)]+tr[rs(p)])%mod;}
void pushdown(int p,int pl,int pr){
    if(!tag[p])return;
    int mid=(pl+pr)>>1;
    addtag(ls(p),pl,mid,tag[p]);
    addtag(rs(p),mid+1,pr,tag[p]);
    tag[p]=0;
}
void build(int p,int pl,int pr){
    tag[p]=0;
    if(pl==pr){
        tr[p]=w_new[pl]%mod;
        return;
    }
    int mid=(pl+pr)>>1;
    build(ls(p),pl,mid);
    build(rs(p),mid+1,pr);
    pushup(p);
}
void update(int L,int R,int p,int pl,int pr,int d){
    if(L<=pl&&pr<=R){addtag(p,pl,pr,d);return;}
    pushdown(p,pl,pr);
    int mid=(pl+pr)>>1;
    if(L<=mid)update(L,R,ls(p),pl,mid,d);
    if(R>mid)update(L,R,rs(p),mid+1,pr,d);
    pushup(p);
}
ll query(int L,int R,int p,int pl,int pr){
    if(L<=pl&&pr<=R)return tr[p]%=mod;
    pushdown(p,pl,pr);
    ll res=0,mid=(pl+pr)>>1;
    if(L<=mid)res+=query(L,R,ls(p),pl,mid);
    if(R>mid)res+=query(L,R,rs(p),mid+1,pr);
    return res%mod;
}
//树链剖分-----------------------------------------------
int son[N],id[N],f[N],deep[N],sz[N],top[N],num;
void dfs1(int x,int fa){
    deep[x]=deep[fa]+1;
    f[x]=fa;
    sz[x]=1;
    for(int i=head[x];~i;i=edge[i].nxt){
        int y=edge[i].to;
        if(y==fa)continue;
        dfs1(y,x);
        sz[x]+=sz[y];
        if(!son[x]||sz[son[x]]<sz[y])son[x]=y;
    }
}
void dfs2(int x,int topx){
    id[x]=++num;
    w_new[num]=w[x];
    top[x]=topx;
    if(!son[x])return;
    dfs2(son[x],topx);
    for(int i=head[x];~i;i=edge[i].nxt){
        int y=edge[i].to;
        if(y!=f[x]&&y!=son[x])dfs2(y,y);
    }
}
void update_range(int x,int y,int z){
    while(top[x]!=top[y]){
        if(deep[top[x]]<deep[top[y]])swap(x,y);
        update(id[top[x]],id[x],1,1,n,z);
        x=f[top[x]];
    }
    if(deep[x]>deep[y])swap(x,y);
    update(id[x],id[y],1,1,n,z);
}
int query_range(int x,int y){
    int ans=0;
    while(top[x]!=top[y]){
        if(deep[top[x]]<deep[top[y]])swap(x,y);
        ans=(ans+query(id[top[x]],id[x],1,1,n))%mod;
        x=f[top[x]];
    }
    if(deep[x]>deep[y])swap(x,y);
    ans=(ans+query(id[x],id[y],1,1,n))%mod;
    return ans;
}
void update_tree(int x,int k){
    update(id[x],id[x]+sz[x]-1,1,1,n,k);
}
int query_tree(int x){
    return query(id[x],id[x]+sz[x]-1,1,1,n)%mod;
}
void solve(){
    cin>>n>>m>>r>>mod;
    init();
    for(int i=1;i<=n;++i)cin>>w[i];
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        addedge(u,v);addedge(v,u);
    }
    dfs1(r,0);
    dfs2(r,r);
    build(1,1,n);
    while(m--){
        int k,x,y,z;cin>>k;
        switch(k){
            case 1:cin>>x>>y>>z;update_range(x,y,z);break;
            case 2:cin>>x>>y;cout<<query_range(x,y)<<'\n';break;
            case 3:cin>>x>>y;update_tree(x,y);break;
            case 4:cin>>x;cout<<query_tree(x)<<'\n';break;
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