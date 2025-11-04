#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
#define inf 0x3fffffff
const int N = 1e3 + 10;
const int mod = 10007;
int n,k,m;
ll dp[N][15];

struct edge{
    int v,next;
    ll w;
}e[1000005];

int cnt = 0;
int head[N];
void add(int u, int v ,ll w){
    e[++cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt; 
}

void dijkstra(int s){
    for(int i = 1; i <= n; i++){
        for(int j = 0; j <= k; j++){
            dp[i][j] = 1e10;
        }
    }
    dp[s][0] = 0;
    queue<pair<int,int>> q;
    q.push({s,0});
    while(!q.empty()){
        auto t = q.front(); q.pop();
        int u = t.first, y = t.second;
        for(int i = head[u]; i; i = e[i].next){
            int v = e[i].v;
            ll w = e[i].w;
            if(y < k){
                if(dp[v][y+1] > dp[u][y]){
                    dp[v][y+1] = dp[u][y];
                    q.push({v,y+1});
                }
            }
            if(y == 0 || y == k){
                if(dp[v][y] > dp[u][y] + w){
                    dp[v][y] = dp[u][y] + w;
                    q.push({v,y});
                }
            }
        }
    }

}

int main(){
    cin >> n >> k >> m;
    for(int i = 1; i <= m; i++){
        int u,v;
        ll w;
        cin >> u >> v >> w;
        u++;
        v++;
        add(u,v,w);
        add(v,u,w);
    }
    dijkstra(1);
    cout << min(dp[n][k], dp[n][0]) << endl;
	return 0;
}