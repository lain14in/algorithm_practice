//分析分段函数单调性即可，特判分段点边界、区间为单点时的特殊情况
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
    int n,a,b,k;cin>>n>>a>>b>>k;
    if(n-a-b+1<0||(n>1&&a==1&&b==1)){cout<<"-1\n";return;}
    if(b==1&&k==1)cout<<"1\n";
    else if(k<=a)cout<<n-a+k<<'\n';
    else if(k<=a+b-2)cout<<n-k+1<<'\n';
    else if(k==a+b-1)cout<<"1\n";
    else cout<<n-k+2<<'\n';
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