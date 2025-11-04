#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 500005;
int n,m,s,a,b;
vector<int> g[N];
int fa[N],dep[N],son[N],sz[N];
int top[N];

void dfs1(int u,int f){
    fa[u] = f;
    dep[u] = dep[f] + 1;
    sz[u] = 1;
    for(auto v:g[u]){
        if(v == f) continue;
        dfs1(v,u);
        sz[u] += sz[v];
        if(sz[v] > sz[son[u]]) son[u] = v;
    }
}

void dfs2(int u,int t){
    top[u] = t;
    if(son[u]) dfs2(son[u],t);
    for(auto v:g[u]){
        if(v == fa[u] || v == son[u]) continue;
        dfs2(v,v);
    }
}

int lca(int u,int v){
    while(top[u] != top[v]){
        if(dep[top[u]] < dep[top[v]]) swap(u,v);
        u = fa[top[u]];
    }
    return dep[u] < dep[v] ? u : v;
}

int main(){

    cin >> n >> m >> s;
    for(int i = 1;i < n;i++){
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    dfs1(s,0);
    dfs2(s,s);

    for(int i = 1; i <= m; i++){
        cin >> a >> b;
        cout << lca(a,b) << endl;
    }

    return 0;
}