#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f;
const int N = 10005;
int n,ans;

struct edge{
    int to,next;
}e[N << 1];

int head[N],cnt;
void insert(int from, int to){
    e[++cnt].to = to;
    e[cnt].next = head[from];
    head[from] = cnt;
}

int sizee[N], w[N], dp[N];
//初始化sizee和dp[1]
void dfs(int u, int fa, int dep){
    sizee[u] = w[u]; //sizee不是节点个数了，而是节点权值和
    for(int i = head[u]; i; i = e[i].next){
        if(e[i].to != fa){
            dfs(e[i].to, u, dep + 1);
            sizee[u] += sizee[e[i].to];
        }
    }
    dp[1] += w[u] * dep;
}

void dfs2(int u, int fa){
    for(int i = head[u]; i; i = e[i].next){
        if(e[i].to != fa){
            dp[e[i].to] = dp[u] + sizee[1] - 2 * sizee[e[i].to];
            dfs2(e[i].to, u);
        }
    }
    ans = min(ans, dp[u]);
}


int main(){
    ans = 1000000000;
    cin >> n;
    for(int i = 1; i <= n; i++){
        cin >> w[i];
        int a,b;
        cin >> a >> b;
        if(a) insert(i,a), insert(a,i);
        if(b) insert(i,b), insert(b,i);
    }

    dfs(1,0,0);
    dfs2(1,0);

    printf("%d\n", ans);

    return 0;
}