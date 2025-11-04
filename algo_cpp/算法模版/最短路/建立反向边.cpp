#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005;
const int inf = 0x3f3f3f3f;
int n,m;

int head[N] = {0};
struct edge{
    int v,w,next;
}e[N<<1];

int cnt = 0;
void insert(int u,int v,int w){
    e[++cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}



int dis[N<<1], vis[N<<1];

priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;

void dijkstra(int s){
    for(int i = 0;i <= 2*n; i++) dis[i] = inf;
    dis[s] = 0;
    q.push({0,s});

    while(!q.empty()){
        auto t = q.top(); q.pop();
        int u = t.second;
        if(vis[u]) continue;
        vis[u] = 1;
        for(int i = head[u];i;i = e[i].next){
            int v = e[i].v;
            if(dis[v] > dis[u] + e[i].w){
                dis[v] = dis[u] + e[i].w;
                q.push({dis[v],v});
            }
        }   
    }
}

int main()
{   
    cin >> n >> m;
    for(int i = 1; i <= m ; i++){
        int u,v,w;
        cin >> u >> v >> w;
        insert(u,v,w); //正边
        insert(v+n,u+n,w); //反边，+n可以保证正反边不冲突 
    }
    ll ans = 0;
    dijkstra(1);
    for(int i = 2; i <= n; i++){
        ans += dis[i];
    }
    dijkstra(n+1);
    for(int i = n+2; i <= 2*n; i++){
        ans += dis[i];
    }
    cout << ans << endl;
    return 0;

}