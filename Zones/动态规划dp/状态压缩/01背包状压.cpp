//https://atcoder.jp/contests/abc322/tasks/abc322_e?lang=en&utm_source=chatgpt.com
//时间复杂度 O(nk(p+1)^k)，最多约 3.89*10^6 次运算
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
void solve(){
    int n,k,p;cin>>n>>k>>p;
    int S=1;
    for(int i=0;i<k;++i)S*=p+1;
    vector<ll>dp(S,INF);
    dp[0]=0;
    for(int i=1;i<=n;++i){
        ll c;cin>>c;
        vector<int>a(k);
        for(int j=0;j<k;++j)cin>>a[j];
        for(int s=S-1;s>=0;--s){
            if(dp[s]==INF)continue;
            int x=s,t=0,w=1;//临时拷贝方便处理当前位x,新状态t,当前位进制w
            for(int j=0;j<k;++j){
                int v=x%(p+1);//取出当前位权重
                x/=p+1;//去掉当前位
                v=min(p,v+a[j]);//选择方案，增加当前权重
                t+=v*w;//重新压缩状态
                w*=p+1;//下一位权值
            }
            dp[t]=min(dp[t],dp[s]+c);
        }
    }
    cout<<(dp[S-1]==INF?-1:dp[S-1]);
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