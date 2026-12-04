#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n;cin>>n;
    vector<int>a(n),b(n);
    for(int i=0;i<n;++i){
        string x;cin>>x;
        int y=stoi(x);
        int z=x.back()-'0';
        if(z>=5)a[i]=y+1;
        else a[i]=y;
        if(z>=6)b[i]=y+1;
        else if(z<=4)b[i]=y;
        else if(z==5){
            if(y%2==0)b[i]=y;
            else b[i]=y+1;
        }
    }
    for(int &x:a)cout<<x<<' ';
    cout<<'\n';
    for(int &x:b)cout<<x<<' ';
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
/*
4
7.5
0.0
13.9
2026.5
*/