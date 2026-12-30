//https://atcoder.jp/contests/abc477/tasks/abc477_c
//kmp区间查询是否存在匹配串,二分或者前缀和预处理。此为练习示范，本题其实数据小可以暴力
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=4e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int nxt[N];
void solve(){
    int q;cin>>q;
    string s,t;cin>>s>>t;
    int n=s.size(),m=t.size();
    s=" "+s,t=" "+t;
    for(int i=2,j=0;i<=m;++i){
        while(j&&t[i]!=t[j+1])j=nxt[j];
        if(t[i]==t[j+1])++j;
        nxt[i]=j;
    }
    vector<int>p;
    for(int i=1,j=0;i<=n;++i){
        while(j&&s[i]!=t[j+1])j=nxt[j];
        if(s[i]==t[j+1])++j;
        if(j==m){
            p.push_back(i-m+1);//还可以用前缀和预处理,标记有起点sum[i-m+1]=1;之后累加求和
            j=nxt[j];
        }
    }
    while(q--){
        int l,r;cin>>l>>r;
        int pos=lower_bound(p.begin(),p.end(),l)-p.begin();
        if(pos<(int)p.size()&&p[pos]+m-1<=r)cout<<"Yes\n";//特判区间长度够m,然后sum[r-m+1]-SUM[l-1]>0则有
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