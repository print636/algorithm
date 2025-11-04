#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 300;
int n,p;
vector<int> g[N]; //储存树
int a[N] = {0}; //表示出度
int sum[N] = {0}; //储存子树i的大小
int dp[N][N]; // 表示在节点u保留j个点最少要删去几条边
int ans;

//题意：最小切掉几条边能够切出一颗大小为p的树

void dfs(int u){
    sum[u] = 1; 
    for(auto v:g[u]){
        dfs(v);
        sum[u] += sum[v]; //大小累加
        
        for(int i = sum[u]; i >= 1; i--){
            for(int k = 1; k < i; k++){
                dp[u][i] = min(dp[u][i],dp[u][i-k] + dp[v][k] - 1); //减1的原因是u要割掉v来算dp[u][i-k]
                //而dp[v][c]k]也是要割掉u来算，重复割了一条，所以要减一
            }
        }
    }
}


int main(){
    
    cin >> n >> p;
    for(int i = 1;i < n;i++){
        int u,v;
        cin >> u >> v;
        g[u].push_back(v);
        a[u]++;
        
    }
    memset(dp,inf,sizeof(dp)); //初始化为无穷大,可以除掉非法状态
    for(int i = 1; i <= n; i++){
        dp[i][1] = a[i]; //初始化：把子树全切掉，若不为根节点的话切父节点的1次后面会加，先省略
    }
    //题中默认了1为根节点，所以不需要找
    dfs(1);
    ans = dp[1][p];
    for(int i = 2; i <= n; i++){
        ans = min(ans, dp[i][p] + 1);//加上与父亲的边
    }
    cout << ans << endl;
    
    return 0;
}