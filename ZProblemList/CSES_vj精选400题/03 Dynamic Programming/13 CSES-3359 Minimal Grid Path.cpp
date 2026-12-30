#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=3000+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
char a[N][N];
bool dp[N][N];//dp[i][j]:能否以当前层最小字典序前缀到达(i,j)
void solve(){
    int n;cin>>n;
    for(int i=1;i<=n;++i){
        string s;cin>>s;
        copy(s.begin(),s.end(),a[i]+1);
    }
    string ans;
    ans+=a[1][1];
    dp[1][1]=1;
    for(int k=3;k<=2*n;++k){//枚举反对角线i+j=k
        char mn='Z';
        int l=max(1,k-n),r=min(n,k-1);
        for(int i=l;i<=r;++i){//找本层可达最小字母
            int j=k-i;
            if(dp[i-1][j]||dp[i][j-1])mn=min(mn,a[i][j]);
        }
        for(int i=l;i<=r;++i){//保留最优位置
            int j=k-i;
            if((dp[i-1][j]||dp[i][j-1])&&a[i][j]==mn)dp[i][j]=1;
        }
        ans+=mn;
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