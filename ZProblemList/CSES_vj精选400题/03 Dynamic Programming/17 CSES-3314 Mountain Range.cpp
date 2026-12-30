//单调栈dp
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int h[N],L[N],R[N],id[N];//L[i],R[i]表示左/右第一个严格更高的山的位置
int dp[N];//dp[i]表示以第i座山为终点最多访问的山数
bool cmp(int x,int y){
    return h[x]>h[y];
}
void solve(){
    int n;cin>>n;
    for(int i=1;i<=n;++i)cin>>h[i],id[i]=i;
    stack<int>st;
    for(int i=1;i<=n;++i){
        while(!st.empty()&&h[st.top()]<=h[i])st.pop();
        if(!st.empty())L[i]=st.top();
        st.push(i);
    }
    while(!st.empty())st.pop();
    for(int i=n;i>=1;--i){
        while(!st.empty()&&h[st.top()]<=h[i])st.pop();
        if(!st.empty())R[i]=st.top();
        st.push(i);
    }
    sort(id+1,id+n+1,cmp);
    int ans=0;
    for(int i=1;i<=n;++i){
        int u=id[i];
        dp[u]=max(dp[L[u]],dp[R[u]])+1;
        ans=max(ans,dp[u]);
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