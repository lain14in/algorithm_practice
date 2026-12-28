#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll p[63];
int cnt;
void init(){
    memset(p,0,sizeof p);
    cnt=0;
}
bool insert(ll x){//插入线性基
    while(x){
        int i=63-__builtin_clzll(x);//最高位
        if(!p[i]){
            p[i]=x;
            ++cnt;
            return 1;
        }
        x^=p[i];//消去最高位
    }
    return 0;
}
bool check(ll x){//判断能否异或得到x
    while(x){
        int i=63-__builtin_clzll(x);
        if(!p[i])return 0;
        x^=p[i];
    }
    return 1;
}
ll query_max(ll x=0){//最大异或和
    for(int i=62;i>=0;--i)
        x=max(x,x^p[i]);
    return x;
}
ll query_min(){//最小非零异或和
    for(int i=0;i<=62;++i)
        if(p[i])return p[i];
    return -1;
}
void solve(){
    init();
    int n;cin>>n;
    for(int i=1;i<=n;++i){
        ll x;cin>>x;
        insert(x);
    }
    cout<<query_max()<<'\n';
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