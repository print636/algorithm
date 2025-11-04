#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 100005;
int n,m,s;
int dp[N],cnt[N],vis[N],pre[N];
queue<int > q;

int head[N] = {0};
struct edge{
    int v,w,next;
}e[N<<1];
int c = 0;
void insert(int u,int v,int w){
    e[++c].v = v;
    e[c].w = w;
    e[c].next = head[u];
    head[u] = c;
}


bool spfa(int s){
    memset(dp,inf,sizeof(dp));
    dp[s] = 0; vis[s] = 1; q.push(s);
    while(!q.empty()){
        int u = q.front(); q.pop();
        vis[u] = 0;
        for(int i = head[u]; i; i = e[i].next){
            int v = e[i].v,w = e[i].w;
            if(dp[v] > dp[u] + w){
                dp[v] = dp[u] + w;
                pre[v] = u;
                cnt[v] = cnt[u] + 1;
                if(cnt[v] >= n) return true; //有环了
                if(!vis[v]){vis[v] = 1; q.push(v);} //变得更小又有资格入队了
            }
        }
    }
    return false;
}

void dfs_path(int u){
    if(u == 1) {printf("%d ", u); return;}
    dfs_path(pre[u]);
    printf("%d ", u);
}


int main(){
    cin >> n >> m >> s;
    for(int i = 1; i <= m; i++){
        int u,v,w;
        cin >> u >> v >> w;
        insert(u,v,w);
    }

    spfa(s);

    for(int i = 1; i <= n; i++){
        if(dp[i] == inf){
            printf("2147483647 ");
            continue;
        } 
        printf("%d ",dp[i]);
    }

    return 0;
}