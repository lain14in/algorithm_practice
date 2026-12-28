//https://qoj.ac/contest/2908/problem/15317
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=43046721+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int dp[N],p[20];
void solve(){
    int n;cin>>n;
    p[0]=1;
    for(int i=1;i<20;++i)p[i]=p[i-1]*3;//三进制权重
    for(int t=0;t<(1<<n);++t){
        int s=0;
        for(int j=0;j<n;++j)//二进制转三进制
            if((t>>j)&1)s+=p[j];
        cin>>dp[s];//输入没有问号的位置（二进制的位置）
    }
    int ans=0;
    for(int s=0;s<p[n];++s){
        int x=s;
        for(int j=0;j<n;++j){//找问号
            if(x%3==2){
                dp[s]=dp[s-p[j]]+dp[s-2*p[j]];
                break;
            }
            x/=3;
        }
        ans^=dp[s];
    }
    cout<<ans;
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