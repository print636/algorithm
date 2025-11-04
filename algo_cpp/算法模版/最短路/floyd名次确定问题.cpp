#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 101;
int n,m;
int a[10005];
int dp[N][N];
int p[N][N];
int ans = 0;

void floyd(){
    for(int k = 1; k <= n; k++){
        for(int i = 1; i <= n; i++){
            for(int j = 1; j <= n; j++){
                dp[i][j] = dp[i][j] || (dp[i][k] && dp[k][j]);
                p[i][j] = k; //记录插点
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
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            if(i == j) dp[i][j] = 1;
            else dp[i][j] = 0;
        }
    }

    for(int i = 1; i <= m; i++){
        int u,v;
        cin >> u >> v;
        dp[u][v] = 1;
    }
    floyd();
    
    for(int i = 1; i <= n; i++){
        int a = 1;
        for(int j = 1; j <= n; j++){
            if(i == j) continue;
            else{
                a = a && (dp[i][j] || dp[j][i]);  //这里的a作用：必须所有都有边才为1否则为0，表达更方便 
            }
        }
        ans += a;
    }

    cout << ans << endl;

    return 0;
}