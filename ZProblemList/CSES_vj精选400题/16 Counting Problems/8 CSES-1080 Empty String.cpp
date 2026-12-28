#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=500+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll dp[N][N],C[N][N];//dp[l][r]表示将区间[l,r]内的字符全部删除的方案数
void init(){
    for(int i=0;i<N;++i){
        C[i][0]=C[i][i]=1;
        for(int j=1;j<i;++j)C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;
    }
}
void solve(){
    string s;cin>>s;
    int n=s.size();s=" "+s;
    if(n&1){cout<<0;return;}
    for(int i=1;i<=n+1;++i)dp[i][i-1]=1;//空区间什么都不做是1
    for(int len=2;len<=n;len+=2){
        for(int l=1;l+len-1<=n;++l){
            int r=l+len-1;
            for(int k=l+1;k<=r;k+=2){//枚举与l配对的位置
                if(s[l]!=s[k])continue;
                dp[l][r]=(dp[l][r]+dp[l+1][k-1]*dp[k+1][r]%MOD*C[len/2][(k-l+1)/2]%MOD)%MOD;
            }//从总操作(len/2个)位置中选择[l,k]的k-l+1个进行第一组操作
        }
    }
    cout<<dp[1][n];
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int T=1;
    // cin>>T;
    while(T--){
        solve();
    }
    return 0;
}