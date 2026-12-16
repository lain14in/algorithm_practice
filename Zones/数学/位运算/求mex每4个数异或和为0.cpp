//https://codeforces.com/contest/2297/problem/C
//0,1,2,3,...,n异或前缀和周期是4
//当前下标%4=  1,2,3,0 （从0开始n=0,n=1,...）
//前缀异或和=n-1,1,n,0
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
    int n;cin>>n;
    if(n%4==3)cout<<0;
    else if(n%4==0||n==1)cout<<1;
    else cout<<2;
    cout<<'\n';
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