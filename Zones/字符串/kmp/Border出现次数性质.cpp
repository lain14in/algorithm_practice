//https://ac.nowcoder.com/acm/problem/15165
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int nxt[N];
void solve(){
    string s;cin>>s;
    int n=s.size();
    s=" "+s;
    int mx=0;
    for(int i=2,j=0;i<=n;++i){
        while(j&&s[i]!=s[j+1])j=nxt[j];
        if(s[i]==s[j+1])++j;
        nxt[i]=j;
        if(i<n)mx=max(mx,j);
    }
    int ans=nxt[n];
    if(ans>mx)ans=nxt[ans];//nxt[n]>mx,最长Border的Border必然至少出现三次（长度非零时）
    if(ans)cout<<s.substr(1,ans)<<'\n';//nxt[n]<=mx最长Border在内部也出现过,直接输出
    else cout<<"Just a legend\n";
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