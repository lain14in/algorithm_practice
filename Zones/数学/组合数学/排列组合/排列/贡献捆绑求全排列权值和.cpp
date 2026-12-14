//https://codeforces.com/contest/2293/problem/D
//将连续相同段数转化为相邻不同元素对数加一，
//利用贡献法枚举值不同的有序元素对，通过捆绑法计算每对贡献 (n-1)!，最后加上基础贡献 n!.
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=998244353;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
void solve(){
    int n;cin>>n;
    map<int,ll>mp;
    for(int i=0;i<n;++i){
        int x;cin>>x;
        ++mp[x];
    }
    ll ans=n;
    for(auto it=mp.begin();it!=mp.end();++it)
        ans=(ans+it->second*(n-it->second)%mod)%mod;
    for(ll i=2;i<=n-1;++i)ans=ans*i%mod;
    cout<<ans<<'\n';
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
ans=n!+(n-1)!∑cnt_x(n-cnt_x)
1，任意排列贡献权值：1+相邻不同的元素对数；有n!个排列，基础贡献n!
2，统计相邻不同有序元素对数(x,y)，x出现cnt_x次，不为x的y有n-cnt_x种选择。乘法原理cnt_x(n-cnt_x)种
   然后枚举所有不同x，故∑cnt_x(n-cnt_x)
3，将x、y捆绑在一起，接下来n-1个数，(n-1)!种排列即(n-1)!∑cnt_x(n-cnt_x)
*/