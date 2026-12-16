#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5;
int f(int n,int k){
    if(n==1)return 1;
    int cnt=(n+1)/2;
    if(k<=cnt){
        int x=2*k;
        return x>n?x-n:x;
    }else{
        int x=f(n/2,k-cnt);
        return n&1?2*x+1:2*x-1;
    }
}
void solve(){
    int n,k;cin>>n>>k;
    cout<<f(n,k)<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--)solve();
    return 0;
}