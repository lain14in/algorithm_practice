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
//奇数台阶操作可以全抵消。偶数台阶的异或和为0就必败
void solve(){
    int n;cin>>n;
    int s=0;
    for(int i=0,x;i<n;++i){
        cin>>x;
        if(i&1)s^=x;
    }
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