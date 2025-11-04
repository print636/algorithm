#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 3005;
int n,m;
int money[N];

struct edge{
    int v,next,w;
}e[N<<1];

int head[N];
int cnt = -1;
void insert(int u,int v,int w){
    e[++cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}

int dp[N][N]; 
int num[N] = {0};

void dfs(int u, int fa){

    dp[u][0] = 0;
    if(u > n - m){
        dp[u][1] = money[u];
        num[u] = 1;
        return;
    }

    for(int i = head[u]; i!=-1; i = e[i].next){

        int v = e[i].v;
        if(v == fa) continue;

        dfs(v,u);
        num[u] += num[v];

        for(int j = num[u]; j > 0; j--){  // 容量倒序保证无重复物品
            for(int k = 1; k <= num[v]; k++){ //这里取不取等号取决于是否一定要过u节点
                dp[u][j] = max(dp[u][j],dp[u][j-k]+dp[v][k] - e[i].w); //关键式子，很多类似的
            }
        }
    }
}

int main(){
    cin >> n >> m;

    memset(dp,-inf,sizeof(dp)); 
    memset(head,-1,sizeof(head));
    
    for(int i = 1; i <= n - m; i++){
        int kk;
        cin >> kk;
        while(kk--){
            int v,w;
            cin >> v >> w;
            insert(i,v,w);
            insert(v,i,w);
        }
    }

    for(int i = n-m+1; i <= n; i++){
        cin >> money[i];
    }

    dfs(1,-1);
    for(int i = n; i >= 0; i--){
        if(dp[1][i] >= 0){
            cout << i << endl;
            return 0;
        }
    }
    
    return 0;
}