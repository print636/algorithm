#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3fffffff;
const int N = 205;
int n,m;
int a[205];
int dp[N][N];
int p[N][N];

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
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            if(i == j) dp[i][j] = 0;
            else dp[i][j] = 2000005;
        }
    }

    for(int i = 1; i <= m; i++){
            int u,v,w;
            cin >> u >> v >> w;
            u++, v++;
            dp[u][v] = min(dp[u][v], w);
            dp[v][u] = min(dp[v][u], w);
        }
    

    int q;
    cin >> q;
    int pos = 1;
    int tmp = 1;
    while(q--){
        int u,v,tt;
        cin >> u >> v >> tt;
        u++, v++;
        
        if(a[u] > tt || a[v] > tt){
            cout << "-1" << endl;
            continue;
        } 
        while(a[pos] <= tt && pos <= n){
            pos++;
        }
        pos--;
        for(int k = tmp; k <= pos; k++){
            for(int i = 1; i <= n; i++){
                for(int j = 1; j <= n; j++){
                    if(dp[i][j] > dp[i][k] + dp[k][j]){
                        dp[i][j] = dp[i][k] + dp[k][j];
                        p[i][j] = k; //记录插点
                    }
                }
            }
        }
        if(dp[u][v] >= 2000005){
            cout << "-1" << endl;
        }
        else{
            cout << dp[u][v] << endl;
        }
        tmp = pos + 1;
    }
    
    

    return 0;
}