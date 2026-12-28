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
void solve(){//偶数堆你我各一轮又会变成偶数。奇数堆先手N，故有一个奇数堆那就first
    int n;cin>>n;
    bool ok=0;
    for(int i=0,x;i<n;++i){
        cin>>x;
        if(x&1)ok=1;
    }
    if(ok)cout<<"first\n";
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