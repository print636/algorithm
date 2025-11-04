#include<bits/stdc++.h>
using namespace std;
const int N = 50005;
const int M = 1e7 + 10;

struct edge {
    int v, w, fail;
    edge() {}
    edge(int _v, int _w, int _fail) {
        v = _v;
        w = _w;
        fail = _fail;
    }
} e[M];
int head[N], len;
void init() {
    memset(head, -1, sizeof(head));
    len = 0;
}
void add(int u, int v, int w) {
    e[len] = edge(v, w, head[u]);
    head[u] = len++;
}
int n, m;
int dis[N], in[N];
bool vis[N];
bool spfa(int u) {
    memset(vis, false, sizeof(vis));
    vis[u] = true;
    memset(dis, -1, sizeof(dis));
    dis[u] = 0;
    memset(in, 0, sizeof in);
    in[u] = 1;
    queue<int> q;
    q.push(u);
    while (!q.empty()) {
        u = q.front();
        q.pop();
        vis[u] = false;
        for (int j = head[u]; ~j; j = e[j].fail) {
            int v = e[j].v;
            int w = e[j].w;
            if (dis[v] < dis[u] + w) {
                dis[v] = dis[u] + w;
                if (!vis[v]) {
                    q.push(v);
                    vis[v] = true;
                    ++in[v];
                    if (in[v] > n + m + 1) return true;
                }
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    cin >> n >> m;

    for(int i = 1; i <= n; ++i){
        for(int j = 1; j <= m; ++j){
            char ch;
            cin >> ch;
            if(ch == '>'){
                add(j+n,i,1);
            }
            else if(ch == '<'){
                add(i,j+n,1);
            }
            else if(ch == '='){
                add(i,j+n,0);
                add(j+n,i,0);
            }
        }
    }

    for (int i = 1; i <= n+m; i++) add(0, i, 1);
    if (spfa(0)){
        cout << "No" << endl;
    }
    else{
        cout << "Yes" << endl;
        for(int i = 1; i <= n; i++){
            cout << dis[i] << " ";
        }
        cout << endl;
        for(int i = n + 1; i <= n + m; i++){
            cout << dis[i] << " ";
        }
    }
    return 0;
}