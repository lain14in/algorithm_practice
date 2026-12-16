#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
const int N=1e6+5,mod=1e9+7;
ll qpow(ll a,ll b,ll m){
    ll r=1;
    while(b){
        if(b&1)r=(i128)r*a%m;
        a=(i128)a*a%m;
        b>>=1;
    }
    return r;
}
bool wit(ll a,ll n){
    ll u=n-1;
    int t=0;
    while((u&1)==0)u=u>>1,t++;
    ll x1=qpow(a,u,n),x2;
    for(int i=1;i<=t;++i){
        x2=qpow(x1,2,n);
        if(x2==1&&x1!=1&&x1!=n-1)return 1;
        x1=x2;
    }
    if(x1!=1)return 1;
    return 0;
}
int mr(ll n,int s){
    if(n<2)return 0;
    if(n==2)return 1;
    if(n%2==0)return 0;
    for(int i=0;i<s&&i<n;++i){
        ll a=rand()%(n-1)+1;
        if(wit(a,n))return 0;
    }
    return 1;
}
void solve(){
    ll n;cin>>n;
    if(n==1||n==2){cout<<n+1<<'\n';return;}
    if(n&1)++n;
    ++n;
    while(!mr(n,50))n+=2;
    cout<<n<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--)solve();
    return 0;
}