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
struct E{
    int l,r;
    bool operator<(E b){
        if(r!=b.r)return r<b.r;
        return l>b.l;
    }
};
void solve(){
    int n;cin>>n;
    vector<E>a(n);
    for(int i=0;i<n;++i)cin>>a[i].l>>a[i].r;
    sort(a.begin(),a.end());
    int ans=1;
    for(int i=1,s=a[0].r;i<n;++i){
        if(s>a[i].l)continue;
        ++ans,s=a[i].r;
    }
    cout<<ans;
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