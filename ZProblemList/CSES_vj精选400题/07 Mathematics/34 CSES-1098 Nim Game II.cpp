#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
//sg(总)=sg(x1)^sg(x2)^...
//sg(x)=mex{sg(x-1),sg(x-2),sg(x-3)}=x%4
void solve(){
    int n;cin>>n;
    int s=0;
    for(int i=0,x;i<n;++i)cin>>x,s^=x%4;
    if(s)cout<<"first\n";
    else cout<<"second\n";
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