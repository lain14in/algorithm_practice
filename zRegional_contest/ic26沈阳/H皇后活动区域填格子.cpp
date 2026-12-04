#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
int n;
char ans[11][11],a[11][11];
struct E{
    int y;
    char c;
};
void Fill(vector<E>&mp,int row){
    int l=0,r=n-1;
    for(int i=row;i>=0;--i){
        if(mp[row].y>mp[i].y&&l<=mp[i].y)l=mp[i].y+1;
        if(mp[row].y<mp[i].y&&r>=mp[i].y)r=mp[i].y-1;
        for(int j=l;j<=r;++j){
            if(ans[i][j]==0)ans[i][j]=mp[row].c;
        }
    }
}
void solve(){
    cin>>n;
    vector<E>mp(n);
    for(int i=0;i<n;++i)
        for(int j=0;j<n;++j){
            cin>>a[i][j];
            if(a[i][j]!='.'){
                mp[i].c=a[i][j];
                mp[i].y=j;
            }
            ans[i][j]=0;
        }
    for(int i=n-1;i>=0;--i)Fill(mp,i);
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            cout<<ans[i][j];
        }
        cout<<'\n';
    }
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