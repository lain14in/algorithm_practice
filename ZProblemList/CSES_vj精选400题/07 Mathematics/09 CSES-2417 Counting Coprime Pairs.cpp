#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5,mod=1e9+7;
int c[N],mu[N],p[N];
bool v[N];
void init(int n){
    int cnt=0;
    mu[1]=v[1]=1;
    for(int i=2;i<=n;++i){
        if(!v[i])p[cnt++]=i,mu[i]=-1;
        for(int j=0;j<cnt&&1LL*p[j]*i<=n;++j){
            v[p[j]*i]=1;
            mu[p[j]*i]=(i%p[j]?-mu[i]:0);
            if(i%p[j]==0)break;
        }
    }
}
void solve(){
    int n,mx=0;cin>>n;
    for(int i=0,x;i<n;++i){
        cin>>x;
        mx=max(mx,x);
        ++c[x];
    }
    init(mx);
    ll ans=0;
    for(int d=1;d<=mx;++d){
        ll s=0;
        for(int j=d;j<=mx;j+=d)s+=c[j];
        ans+=1LL*mu[d]*s*(s-1)/2;
    }
    cout<<ans;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    return 0;
}