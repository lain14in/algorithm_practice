//https://qoj.ac/contest/4926/problem/25334
//用gcd给m分组，从等差数列的前两项推出公差，再用LCM验证。
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
struct E{
    ll x,w;//x是约数d，w是φ(原数/d)，即这一组有多少个m
    int cnt;//d自身有多少约数
    bool operator<(E b){return x<b.x;}
};
int k,e[16];
ll pw[64][64],phi[16][64];//pw[i][j]=p_i^j，phi[i][j]=φ(p_i^j)
vector<E>a;
void dfs(int i,ll x,ll w,int cnt){//dfs求n的每个约数相关信息
    if(i==k){
        a.push_back({x,w,cnt});
        return;
    }
    for(int j=0;j<=e[i];++j)
        dfs(i+1,x*pw[i][j],w*phi[i][e[i]-j],cnt*(j+1));
}
void solve(){
    cin>>k;
    a.clear();
    for(int i=0;i<k;++i){
        ll p;cin>>p>>e[i];
        pw[i][0]=phi[i][0]=1;
        for(int j=1;j<=e[i];++j){
            pw[i][j]=pw[i][j-1]*p;
            phi[i][j]=pw[i][j]-pw[i][j-1];
        }
    }
    dfs(0,1,1,1);
    sort(a.begin(),a.end());
    int n=a.size();
    ll ans=a[0].w;
    for(int j=0;j<k;++j){
        int s=lower_bound(a.begin(),a.end(),E{pw[j][1],0,0})-a.begin();//只比较x，填pw[j][1]即可，其他元素随意填
        ll l=1;
        for(int i=s;i<n;i+=s){
            ll x=a[i].x;
            if(l%x)l=l/__gcd(l,x)*x;
            if(l==x&&i==(ll)s*(a[i].cnt-1))ans+=a[i].w;//LCM等于x说明没选错；i/s+1等于约数个数a[i].cnt说明没漏选
        }
    }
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
分组关键：
相同的情况放在一起数。 令 \(d=\gcd(m,n)\)，那么能同时整除 \(m,n\) 的数，恰好就是 \(d\) 的所有约数。
因此，同一组 \(d\) 只需要判断一次。又因为 \(m=d\cdot x\)，要求 \(\gcd(x,n/d)=1\)，所以这一组共有 \(\varphi(n/d)\)个\(m\)。
思路：
先按 \(d=\gcd(m,n)\) 分组，因为同组要检查的都是 \(d\) 的约数。把 \(n\) 的约数排序后从 0 编号，第一项一定是 1 的编号 0，
所以公差就是第二项的编号。而 \(d\) 的第二小约数一定是质数，否则它还有一个更小且大于 1 的约数，
所以只需枚举 \(n\) 的质因子编号当公差 s。代码沿 0,s,2s,... 扫描并维护 LCM，扫到 \(d\) 时，
若 LCM 等于 \(d\) 且项数等于 \(d\) 的约数个数，就说明所有约数都选对、也选齐了，把这组的 \(\varphi(n/d)\) 加入答案。
*/