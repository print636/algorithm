//¿ÎœﬂÀ„∑®n + m∏¥‘”∂»

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 2e5 + 10;
const int M = 6e5 + 10;

vector<int> e[N];
vector<pair<int,int>> query[N];
int fa[N];
int vis[N];
int ans[N];

int find(int u){
    if(u == fa[u]) return u;
    return fa[u] = find(fa[u]);
}

void tarjan(int u){
    vis[u] = 1;
    for(auto v : e[u]){
        if(vis[v]) continue;
        tarjan(v);
        fa[v] = u;
    }

    for(auto q : query[u]){
        int v = q.first;
        int id = q.second;
        if(vis[v]){
            ans[id] = find(v);
        }
    }
}

int main(){
    cin >> n >> q >> root;
    for(int i = 1; i < n; i++){
        int a,b;
        cin >> a >> b;
        e[a].push_back(b);
        e[b].push_back(a);
    }
    for(int i = 1; i <= q; i++){
        int a,b;
        cin >> a >> b;
        query[a].push_back({b,i});
        query[b].push_back({a,i});
    }

    for(int i = 1; i <= n; i++){
        fa[i] = i;
    }

    tarjan(root);

    for(int i = 1; i <= q; i++){
        cout << ans[i] << endl;
    }


    return 0;
}