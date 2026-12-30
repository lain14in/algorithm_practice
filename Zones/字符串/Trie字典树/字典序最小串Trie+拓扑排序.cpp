//https://ac.nowcoder.com/acm/contest/28737/A
//利用 Trie 的分叉点批量提取字符串之间的字典序约束，将两两比较转化为沿单条路径建图，再利用拓扑排序判断偏序关系是否合法。
//题意：给定n个互不相同的字符串，可以任意规定字符大小关系，求哪些字符串可能成为字典序最小的串。
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=3e5+5;
int n,tr[N][26],tot,ed[N];
int deg[26];
vector<int>g[26];
string s[30005];
vector<string>ans;
void insert(string &s){
    int u=0;
    for(char c:s){
        int x=c-'a';
        if(!tr[u][x])tr[u][x]=++tot;
        u=tr[u][x];
    }
    ed[u]=1;//标记字符串结束位置
}
bool topo(){
    queue<int>q;
    for(int i=0;i<26;i++)if(!deg[i])q.push(i);
    int cnt=0;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        cnt++;
        for(int v:g[u]){
            if(--deg[v]==0)q.push(v);
        }
    }
    return cnt==26;//所有字符均能进入拓扑序，说明不存在矛盾
}
bool check(string &s){
    for(int i=0;i<26;i++)g[i].clear(),deg[i]=0;//每个候选串独立建图
    int u=0;
    for(char c:s){
        if(ed[u])return false;//存在其他字符串是当前串的真前缀
        int x=c-'a';
        for(int i=0;i<26;i++){//枚举当前公共前缀下的所有分支
            if(i==x||!tr[u][i])continue;
            g[x].push_back(i);//当前字符必须小于其他分支字符
            deg[i]++;//允许重边，拓扑排序时对应消除
        }
        u=tr[u][x];//沿候选串继续向下匹配
    }
    return topo();//判断字符大小约束是否存在环
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        insert(s[i]);
    }
    for(int i=1;i<=n;i++){
        if(check(s[i]))ans.push_back(s[i]);
    }
    cout<<ans.size()<<"\n";
    for(auto &x:ans)cout<<x<<"\n";
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    while(T--)solve();
    return 0;
}
//思路：两字符串的字典序由第一个不同的字符决定，因此可以将大小关系转化为有向图上的偏序约束。
//枚举候选串并沿Trie向下走，每个分叉点代表与其他字符串第一次产生不同的位置。
//从当前字符向所有其他分支字符建边，表示当前字符必须小于其他分支字符。
//若途中遇到字符串结束标记，说明存在其他串是当前串的真前缀，直接判无解。
//最后拓扑排序判环，无环则存在满足所有大小约束的字符排列。
//时间复杂度O(ΣL)，空间复杂度O(ΣL)，其中L为字符串总长度，Σ为字符集大小。