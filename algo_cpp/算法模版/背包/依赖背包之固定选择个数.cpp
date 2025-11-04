#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 505;
int n,m;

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

int dp[N][N], val[N];  //以x为子树中选t门课可获得的最高学分
int sum[N] = {0};  //这个sum记录的是以i为根节点的树的大小，在本题中可有可无，遍历时可以直接用m，也对，不过这样节省了一点点时间。
void dfs(int u, int fa){
    dp[u][1] = val[u];
    sum[u] = 1;
    for(int i = head[u]; i!=-1; i = e[i].next){
        int v = e[i].v;
        if(v == fa) continue;
        dfs(v,u);
        sum[u] += sum[v];
        for(int j = sum[u]; j > 0; j--){  //容量倒序保证无重复物品
            for(int k = 0; k < j; k++){  //不取等号说明一定要过u节点
                dp[u][j] = max(dp[u][j],dp[u][j-k]+dp[v][k]); //关键式子，很多类似的
            }
        }
    }
}

int main(){
    cin >> n >> m;

    memset(dp,-inf,sizeof(dp));
    memset(head,-1,sizeof(head));
    for(int i = 1; i <= n; i++){
        int k,s;
        cin >> k >> s;
        insert(k,i);
        val[i] = s;
    }

    val[0] = 0; //虚的根节点
    m++; //一开始我想：不取虚根节点不是就错了吗，但后面想到了这个虚根节点实则是所有课程的先驱，必须要选，也就浪费了一格，所以要加。

    dfs(0,-1);
    cout << dp[0][m] << endl;
    
    return 0;
}