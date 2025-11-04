#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 101;
int n,m;
int a[10005];
int dp[N][N];
int p[N][N];


void floyd(){
    for(int k = 1; k <= n; k++){
        for(int i = 1; i <= n; i++){
            for(int j = 1; j <= n; j++){
                if(dp[i][j] > dp[i][k] + dp[k][j]){
                    dp[i][j] = dp[i][k] + dp[k][j];
                    p[i][j] = k; //记录插点
                }
            }
        }
    }
}

void path(int i, int j){
    if(p[i][j] == 0) return;
    int k = p[i][j];
    //中序遍历输出
    path(i,k);
    printf("%d", k);
    path(k,j);
}

int main(){

    cin >> n >> m;
    for(int i = 1; i <= m; i++){
        cin >> a[i];
    }

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            if(i == j) dp[i][j] = 0;
            else dp[i][j] = inf;
        }
    }

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            int u,v,w;
            cin >> u >> v >> w;
            dp[u][v] = min(dp[u][v], w);
            dp[v][u] = min(dp[v][u], w);
        }
    }


    floyd();
    int ans= 0;
    for(int i = 1; i <= m-1; i++){
        ans += dp[a[i]][a[i+1]];
    }

    cout << ans << endl;

    return 0;
}