//https://www.luogu.com.cn/problem/P16236
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e5+5;
int n,l,q,r;//l：当前的L数量 q：后面的Q数量 r：后面的?数量
ll dp;//dp当前最大种类数
string s;
int main(){
    cin>>n>>s;
    for(char ch:s){
        if(ch=='Q')++q;
        else if(ch=='?')++r;
    }
    for(int i=0;i<n;++i){
        if(s[i]=='L')++l;
        else if(s[i]=='Q'){--q;dp+=l;}
        else if(s[i]=='?'){
            --r;//选L时未来最多能匹配的Q数量q+r与当前选Q时能和先前的L产生的匹配数量l
            if(q+r>l)++l;//放L
            else dp+=l;//放Q
        }
    }
    cout<<dp;
    return 0;
}
//dp写法：
// void solve(){
//     int n;cin>>n;
//     string s;cin>>s;
//     s=" "+s;
//     vector<ll>dp(n+1,-INF);
//     dp[0]=0;
//     for(int i=1;i<=n;++i){
//         for(int j=i;j>=0;--j){
//             ll x=-INF;
//             if(s[i]!='Q'&&j>0)
//                 x=max(x,dp[j-1]);//填L
//             if(s[i]!='L'&&dp[j]!=-INF)
//                 x=max(x,dp[j]+j);//填Q
//             dp[j]=x;
//         }
//     }
//     cout<<*max_element(dp.begin(),dp.end());
// }