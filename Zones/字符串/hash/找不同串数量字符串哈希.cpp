//https://www.luogu.com.cn/problem/P3370
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
const ll mod1=1e9+7,mod2=1e9+9;
const ll P1=uniform_int_distribution<int>(256,mod1-2)(rng),P2=uniform_int_distribution<int>(256,mod2-2)(rng);
pair<ll,ll>get(string s){
    ll h1=0,h2=0;
    for(char c:s){
        h1=(h1*P1+c)%mod1;
        h2=(h2*P2+c)%mod2;
    }
    return{h1,h2};
}
void solve(){
    int n;cin>>n;
    set<pair<ll,ll>>st;
    while(n--){
        string s;cin>>s;
        st.insert(get(s));
    }
    cout<<(int)st.size();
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