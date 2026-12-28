#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=500+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
char c[N][N];
int h[N][N];
ll ans[26];
void solve(){
    int n,k;cin>>n>>k;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j){
            cin>>c[i][j];
            if(c[i][j]==c[i-1][j])h[i][j]=h[i-1][j]+1;
            else h[i][j]=1;
        }
    for(int u=1;u<=n;++u)
        for(int d=u;d<=n;++d){
            int cnt=0;//当前可选的左边界数量
            for(int j=1;j<=n;++j){//枚举右边界
                if(c[u][j]!=c[d][j]||c[u][j]!=c[u][j-1])cnt=0;//矩形边界断开了
                if(h[d][j]>=d-u+1){//当前列可以作为竖边
                    ++cnt;//当前位置也可以作为左边界
                    ans[c[d][j]-'A']+=cnt;
                }
            }
        }
    for(int i=0;i<k;++i)cout<<ans[i]<<'\n';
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