//https://www.luogu.com.cn/problem/T856112
//把数字当字符串读入，从左到右交替加减每一位。最后得到的差能被 11 整除，原数就能被 11 整除。
//∑奇数位数字≡∑偶数位数字(mod 11)<=>该数为11的倍数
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
    string s;cin>>s;
    int x=0;
    for(int i=0;i<(int)s.size();++i){
        int t=s[i]-'0';
        if(i%2==0)x+=t;
        else x-=t;
    }
    if(x%11==0)cout<<"Yes\n";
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
/*
10≡-1(mod 11)，所以个位、十位、百位、千位的权值对 11 取模后依次是 1,-1,1,-1。
因此原数与从个位开始的交错和对 11 同余。从左往右算，最多让交错和整体变号，整除结果一样。
*/