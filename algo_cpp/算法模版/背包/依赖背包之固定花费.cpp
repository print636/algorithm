#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 200;
int n,m;
int cost[N];
int val[N];

struct edge{
    int v,next;
}e[N<<1];

int head[N];
int cnt = -1;
void insert(int u,int v){
    e[++cnt].v = v;
    e[cnt].next = head[u];
    head[u] = cnt;
}

int dp[N][33000];  //表示在必然！选择节点i时，容积为j的最大价值
int sum[N] = {0};  



//超时做法,复杂度n*m的平方
/* void dfs(int u, int t, int fa){
    
    //分组背包模版（终于理解了呜呜）
    //先遍历每个组
    for(int i = head[u]; i != -1; i = e[i].next){
        int v = e[i].v;
        if(v == fa) continue;

        dfs(v,t-cost[v],u);
        //再遍历背包容量
        for(int j = m - cost[u]; j >= cost[v]; j--)
        {
            //再遍历物品（这里是分配空间）(决策)
            for(int k = 0; k <= j; k++) 
            {
                dp[u][j] = max(dp[u][j],dp[u][j-k]+dp[v][k]);
            }
        }
    }
    //边界(叶)
    //分配大于cost[u],加上自己
    for(int j = m; j >= cost[u]; j--){
        dp[u][j] = dp[u][j-cost[u]] + val[u]; //为什么不用max，因为是必选
    }
    //分配的太少了为0
    for(int j = 0; j < cost[u]; j++) dp[u][j] = 0;

} */

//优化
void dfs(int u,int t, int fa){
    if(t <= 0) return;
    
    for(int i = head[u]; i != -1; i = e[i].next){
        int v = e[i].v;
        if(v == fa) continue;

        //优化
        //j只有小于n-cost[v]，dp[v][j]才能往下走
        for(int j = m - cost[v]; j >= 0; j--)
        {
            dp[v][j] = dp[u][j] + val[v];
        }

        dfs(v,t-cost[v],u);

        //01背包倒着搜
        for(int j = m; j >= cost[v]; j--){
            dp[u][j] = max(dp[u][j],dp[v][j-cost[v]]); //处理在前面已经完了
        }
    }
}

int main(){
	cin >> m >> n;
	memset(head,-1,sizeof(head));
  	
    cnt = -1;
    
	for (int i = 1; i <= n; ++i)
	{
        int x,r;
		scanf("%d%d%d",&cost[i],&x,&r);
        insert(r,i);
        val[i] = x*cost[i];
	}
    n++;
    dfs(0,m,-1);

    int maxx = 0;
    //
    for(int i = 0; i <= m; i++) maxx = max(maxx,dp[0][i]);
	
    cout << maxx << endl;
    return 0;

}