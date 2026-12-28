//https://qoj.ac/contest/2908/problem/15321
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
//将相同数字两两配对，利用配对博弈固定这些数字对异或和的贡献，剩下的单独数字按照数量分类讨论即可。
void solve(){
    int n;cin>>n;
    map<int,int>mp;
    for(int i=1,x;i<=2*n;++i)cin>>x,++mp[x];
    int cnt=0,s=0,r1,r2;
    for(auto [x,c]:mp){
        int num=c/2;//(x,x)的组数
        if(c&1){
            ++cnt;
            if(cnt==1)r1=x;
            else if(cnt==2)r2=x;
            else if(cnt>2){cout<<"Bot\n";return;}
        }
        if(num&1)s^=x;
    }
    if((cnt==0&&s==0)||(cnt==2&&(s==r1||s==r2)))cout<<"Menji\n";
    else cout<<"Bot\n";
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