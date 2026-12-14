//对称性，实时回文只用看前2个
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    string s,t;cin>>s;
    int n=s.size();
    for(int i=0;i<n;++i){
        int m=t.size();
        if(s[i]=='-'){
            if(m==0)continue;
            else t.pop_back();
        }else if(m>=1&&s[i]==t[m-1])continue;
        else if(m>=2&&s[i]==t[m-2])continue;
        else t+=s[i];
    }
    if(t.empty())cout<<"-\n";
    else cout<<t<<'\n';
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