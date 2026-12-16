//https://www.luogu.com.cn/problem/P2801
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,m,len,num;
int a[N],b[N],pos[N],L[1010],R[1010],tag[1010];
void build(int k){
    for(int i=L[k];i<=R[k];++i)b[i]=a[i];
    sort(b+L[k],b+R[k]+1);
}
void init(){
    len=sqrt(n);
    num=(n+len-1)/len;
    for(int i=1;i<=num;++i){
        L[i]=(i-1)*len+1,R[i]=min(i*len,n);
        for(int j=L[i];j<=R[i];++j)pos[j]=i;
        build(i);
    }
}
void update(int l,int r,int d){
    int x=pos[l],y=pos[r];
    if(x==y){
        for(int i=l;i<=r;++i)a[i]+=d;
        build(x);
        return;
    }
    for(int i=l;i<=R[x];++i)a[i]+=d;
    for(int i=L[y];i<=r;++i)a[i]+=d;
    build(x);build(y);
    for(int i=x+1;i<=y-1;++i)tag[i]+=d;
}
int query(int l,int r,int c){
    int x=pos[l],y=pos[r],ans=0;
    if(x==y){
        for(int i=l;i<=r;++i)
            if(a[i]+tag[x]>=c)++ans;
        return ans;
    }
    for(int i=l;i<=R[x];++i)
        if(a[i]+tag[x]>=c)++ans;
    for(int i=L[y];i<=r;++i)
        if(a[i]+tag[y]>=c)++ans;
    for(int i=x+1;i<=y-1;++i){
        int t=lower_bound(b+L[i],b+R[i]+1,c-tag[i])-b;
        ans+=R[i]-t+1;
    }
    return ans;
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i];
    init();
    while(m--){
        char op;int l,r,x;cin>>op>>l>>r>>x;
        if(op=='M')update(l,r,x);
        else cout<<query(l,r,x)<<'\n';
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