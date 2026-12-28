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
bool ask(int x){
    cout<<"? "<<x<<endl;
    string s;
    if(!(cin>>s)||s=="-1")exit(0);
    return s=="YES";
}
void solve(){
    int l=1,r=1e9;
    while(l<r){
        int mid=(l+r)>>1;
        if(ask(mid))l=mid+1;
        else r=mid;
    }
    cout<<"! "<<l<<endl;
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