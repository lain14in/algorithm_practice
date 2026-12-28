#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,MOD=998244353;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n;cin>>n;
    string s;cin>>s;s=" "+s;
    bool ok=0;
    if(s[n-1]=='0'&&s[n]=='0'){cout<<"Yes\n";return;}//x00
    int r=-1e9;//前n-3个位置当中，1最远可以换到的位置，按最后三位分类
    for(int i=1;i<=n-3;++i)//前面的1可以传多远
        if(s[i]=='1')r=max(r+2,i);                   //原后缀     左侧的1传过来
    if(s[n-2]=='0'&&s[n-1]=='0'&&s[n]=='1')ok=r>=n-2;//xx 001      xx 101
    else if(s[n-2]=='0'&&s[n-1]=='1')ok=r>=n-3;      //xx 01x      x1 01x
    else if(s[n-2]=='1')ok=r>=n-4;                   //xx 1xx      1x 1xx
    if(ok)cout<<"Yes\n";
    else cout<<"No\n";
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