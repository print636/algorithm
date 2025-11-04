#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 500005;
int n,m,s,a,b;
vector<int> g[N];

vector<pair<int,int>> query[N];
int fa[N], vis[N], ans[N];

int find(int u){
    if(u == fa[u]) return u;
    return fa[u] = find(fa[u]);
}

void tarjan(int u){
    vis[u] = 1;
    for(auto& v: g[u]){
        if(!vis[v]){
            tarjan(v);
            fa[v] = u;
        }
    }

    for(auto& q: query[u]){
        int v = q.first, k = q.second;
        if(vis[v]){
            ans[k] = find(v);
        }
    }
}

int main(){

    cin >> n >> m >> s;
    for(int i = 1; i <= n-1; i++){
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    for(int i = 1; i <= m; i++){
        cin >> a >> b;
        query[a].push_back({b,i});
        query[b].push_back({a,i});
    }

    for(int i = 1; i <= n; i++){
        fa[i] = i;
    }

    tarjan(s);
    
    for(int i = 1; i <= m; i++){
        cout << ans[i] << endl;
    }

    

    return 0;
}