//https://ac.nowcoder.com/acm/contest/19684/J
//线段树维护区间 DP，用 2*2 矩阵保存两座塔之间的最短路
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,mod=1e9+7;
const ll INF=1LL<<60;
const double eps=1e-9,pi=2*acos(0);
struct matrix{
    ll d[2][2];//d[i][j]:塔i->塔j的最短距离
    matrix(){
        for(int i=0;i<2;++i)
            for(int j=0;j<2;++j)d[i][j]=INF;
    }
};
matrix operator*(const matrix &a,const matrix &b){
    matrix c;
    for(int i=0;i<2;++i)
        for(int j=0;j<2;++j)
            for(int k=0;k<2;++k)
                c.d[i][j]=min(c.d[i][j],a.d[i][k]+b.d[k][j]);
    return c;
}
int n,m;
string s;
ll val[N][3];
matrix tr[N<<2];
matrix tran(int h){//h->h+1
    matrix a;
    a.d[0][0]=val[h][0];
    a.d[1][1]=val[h][1];
    if(s[h]=='/')a.d[0][1]=val[h][2];
    else a.d[1][0]=val[h][2];
    return a;
}
void pushup(int p){tr[p]=tr[p<<1]*tr[p<<1|1];}
void build(int p,int l,int r){
    if(l==r){tr[p]=tran(l);return;}
    int mid=(l+r)>>1;
    build(p<<1,l,mid);
    build(p<<1|1,mid+1,r);
    pushup(p);
}
void update(int p,int l,int r,int h){
    if(l==r){tr[p]=tran(h);return;}
    int mid=(l+r)>>1;
    if(h<=mid)update(p<<1,l,mid,h);
    else update(p<<1|1,mid+1,r,h);
    pushup(p);
}
matrix query(int p,int l,int r,int L,int R){//查[l,r]
    if(L<=l&&r<=R)return tr[p];
    int mid=(l+r)>>1;
    if(R<=mid)return query(p<<1,l,mid,L,R);
    if(L>mid)return query(p<<1|1,mid+1,r,L,R);
    return query(p<<1,l,mid,L,R)*query(p<<1|1,mid+1,r,L,R);
}
void solve(){
    cin>>n>>m>>s;
    s=" "+s;
    for(int i=1;i<n;++i)cin>>val[i][0]>>val[i][1]>>val[i][2];
    build(1,1,n-1);
    while(m--){
        int op;cin>>op;
        if(op==0){//改梯子方向
            int h;char c;cin>>h>>c;
            s[h]=c;
            update(1,1,n-1,h);
        }else if(op==1){//改梯子长度
            int h;cin>>h;
            cin>>val[h][0]>>val[h][1]>>val[h][2];
            if(h<n)update(1,1,n-1,h);
        }else{
            int hs,ht,ps,pt;cin>>hs>>ht>>ps>>pt;
            matrix a=query(1,1,n-1,hs,ht-1);
            ll ans=a.d[ps][pt];
            if(ans==INF)cout<<"-1\n";
            else cout<<ans<<'\n';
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