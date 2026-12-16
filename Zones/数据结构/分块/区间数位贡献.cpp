//https://vjudge.net/problem/HDU-5057
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,B=330,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,m,len,num;            //a[d][i]第i个元素的第d位数字
int a[11][N],cnt[11][10][B];//cnt[d][p][k]第k块中第d位等于p的元素数量
int pos[N],L[B],R[B];
void init(){
    memset(cnt,0,sizeof cnt);
    len=sqrt(n);
    num=(n+len-1)/len;
    for(int i=1;i<=num;++i){
        L[i]=(i-1)*len+1;
        R[i]=min(i*len,n);
        for(int j=L[i];j<=R[i];++j)pos[j]=i;
    }
}
void add(int x,int v){
    int k=pos[x];
    for(int d=1;d<=10;++d){
        a[d][x]=v%10;
        ++cnt[d][a[d][x]][k];
        v/=10;
    }
}
void update(int x,int v){
    int k=pos[x];
    for(int d=1;d<=10;++d)--cnt[d][a[d][x]][k];
    add(x,v);
}
int query(int l,int r,int d,int p){
    int x=pos[l],y=pos[r],ans=0;
    if(x==y){
        for(int i=l;i<=r;++i)
            if(a[d][i]==p)++ans;
        return ans;
    }
    for(int i=l;i<=R[x];++i)
        if(a[d][i]==p)++ans;
    for(int i=L[y];i<=r;++i)
        if(a[d][i]==p)++ans;
    for(int i=x+1;i<y;++i)
        ans+=cnt[d][p][i];
    return ans;
}
void solve(){
    cin>>n>>m;
    init();
    for(int i=1;i<=n;++i){
        int v;cin>>v;
        add(i,v);
    }
    while(m--){
        char op;cin>>op;
        if(op=='S'){
            int x,y;cin>>x>>y;
            update(x,y);
        }else{
            int l,r,d,p;cin>>l>>r>>d>>p;
            cout<<query(l,r,d,p)<<'\n';
        }
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T;cin>>T;
    while(T--){
        solve();
    }
    return 0;
}