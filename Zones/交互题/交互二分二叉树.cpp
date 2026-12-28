//https://qoj.ac/contest/2908/problem/15314
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=3e4+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int fa[N],deep[N],sz[N],ok[N],in[N];
int ask(int u,int k){//u源,k传播距离
    cout<<"? "<<u<<' '<<k<<endl;
    int x;
    if(!(cin>>x)||x==-1)exit(0);
    return x;
}
void solve(){
    int n;cin>>n;
    int l=0,r=0;
    for(int i=2;i<=n;++i){
        cin>>fa[i];
        deep[i]=deep[fa[i]]+1;
        r=max(r,deep[i]);
    }
    while(l<=r){//二分确定目标的深度
        int mid=(l+r)>>1;
        if(ask(1,mid))r=mid-1;
        else l=mid+1;
    }
    int d=l,cnt=0;//d目标深度,cnt可能是目标的节点数量
    for(int i=1;i<=n;++i){//保留根是d的节点
        ok[i]=(deep[i]==d);
        cnt+=ok[i];
    }
    while(cnt>1){
        for(int i=1;i<=n;++i)sz[i]=ok[i];
        int u=n;
        for(;u>1;--u){//从下往上统计子树大小
            if(3*sz[u]>=cnt)break;
            sz[fa[u]]+=sz[u];
        }
        int res=ask(u,d-deep[u]);//是否在u的子树中
        cnt=0;
        for(int i=1;i<=n;++i){//排除非目标点
            in[i]=(i==u||in[fa[i]]);//i是否在子树内
            if(in[i]!=res)ok[i]=0;//删除不符合询问结果的节点
            cnt+=ok[i];
        }
    }
    for(int i=1;i<=n;++i)
        if(ok[i])cout<<"! "<<i<<endl;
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