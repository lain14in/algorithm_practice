//https://www.luogu.com.cn/problem/U521293
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,MOD=1e9+7;
const ll INF=1LL<<62,mod1=1e9+7,mod2=1e9+9;
const double eps=1e-9,pi=2*acos(0);
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
const ll P1=uniform_int_distribution<int>(256,mod1-2)(rng);
const ll P2=uniform_int_distribution<int>(256,mod2-2)(rng);
ll h1[N],h2[N],p1[N],p2[N];
void init(string &s){
    int n=s.size()-1;
    p1[0]=p2[0]=1;
    for(int i=1;i<=n;++i){
        h1[i]=(h1[i-1]*P1+s[i])%mod1;
        h2[i]=(h2[i-1]*P2+s[i])%mod2;
        p1[i]=p1[i-1]*P1%mod1;
        p2[i]=p2[i-1]*P2%mod2;
    }
}
pair<ll,ll>get(int l,int r){
    int len=r-l+1;
    return {(h1[r]-h1[l-1]*p1[len]%mod1+mod1)%mod1,(h2[r]-h2[l-1]*p2[len]%mod2+mod2)%mod2};
}
void solve(){
    int n,q;cin>>n>>q;
    string s;cin>>s;
    s=" "+s;
    init(s);
    while(q--){
        int l1,r1,l2,r2;cin>>l1>>r1>>l2>>r2;
        if((r1-l1==r2-l2)&&(get(l1,r1)==get(l2,r2)))cout<<"Yes\n";
        else cout<<"No\n";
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