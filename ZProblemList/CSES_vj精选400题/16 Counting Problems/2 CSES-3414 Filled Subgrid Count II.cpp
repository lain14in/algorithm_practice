//https://vjudge.net/problem/CSES-3414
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
//dp[i][j]=以(i,j)为右下角的同色矩形数量,h[i][j]当前位置颜色高度
//Σmin(最大高度h,当前高)，看位置单调递减，所以可以用单调栈维护高度位置优化dp
void solve(){
    int n,k;cin>>n>>k;
    vector<vector<ll>>dp(n+1,vector<ll>(n+1)),h(n+1,vector<ll>(n+1));
    vector<ll>ans(k);
    vector<vector<char>>c(n+1,vector<char>(n+1));
    for(int i=1;i<=n;++i){
        stack<int>st;//维护高度严格递增的单调栈，存储列下标
        int l=1;
        for(int j=1;j<=n;++j){
            cin>>c[i][j];
            if(i>1&&c[i][j]==c[i-1][j])h[i][j]=h[i-1][j]+1;
            else h[i][j]=1;
            if(c[i][j]!=c[i][j-1]){//新的连续同色段清空栈
                while(!st.empty())st.pop();
                l=j;
            }
            while(!st.empty()&&h[i][st.top()]>=h[i][j])st.pop();//弹出所有比当前高度高的位置
            if(st.empty())dp[i][j]=(j-l+1)*h[i][j];//当前高度就是最小的
            else{
                int p=st.top();//左侧高度第一个严格小于当前的位置
                dp[i][j]=dp[i][p]+(j-p)*h[i][j];//更小情况的dp处理值+都设置为当前的高度值
            }
            st.push(j);
            ans[c[i][j]-'A']+=dp[i][j];
        }
    }
    for(ll x:ans)cout<<x<<'\n';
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