/*
目前解决
1.两节点要么一个有色一个无色或者都有颜色且为同色（红，蓝），求颜色最多时情况数和红蓝各有多少
思路：以任一节点为根计算子树的红蓝搭配情况（动态规划）并将是否存入ans数组

*/




bool ans[5005];
int n;
int w[5005],dp[5005],tot;
int sizee[5005];
int cnt = 0;

struct edge{
    int to,next;
}e[10005];

int head[10005] = {0};

void insert(int u, int v){
    e[++cnt].to = v;
    e[cnt].next = head[u];
    head[u] = cnt;
}

void dfs(int x, int fa){
    tot = 0;
    int kk = 0;
    memset(dp,0,sizeof(dp));
    memset(w,0,sizeof(w));
    for(int i = head[x]; i; i=e[i].next){
        int v = e[i].to;
        if(v != fa){
            tot++;
            w[tot] = sizee[v];
            kk += sizee[v];
        }
    }
    //由于上面跳过了父节点所以要再加上
    //还有一种方法是只遍历sizee大小不为1的点，但这样每次遍历时sizee大小需要重新计算，当然
    //原本为1的肯定还是1
    w[++tot] = n - kk - 1;

    dp[0] = 1;
    for(int i = 1; i <= tot; i++){
        for(int j = n; j >= w[i]; j--){
            if(dp[j-w[i]] == 1){
                dp[j] = 1;
                ans[j] = 1;
            }
        }
    } 
    for(int i = head[x]; i; i = e[i].next){
        int v = e[i].to;
        if(v != fa){
            dfs(v,x);
        }
    }
}




//求每个以该节点为根的树的大小，初始化
void get_sizee(int x, int fa){
    sizee[x]++;
    for(int i = head[x]; i; i = e[i].next){
        int v = e[i].to;
        if(v != fa){
            get_sizee(v,x);
            sizee[x] += sizee[v];
        }
    }
}

int main(){
    int sum = 0;
    memset(ans, 0 ,sizeof(ans));
    cin >> n;
    for(int i = 1;i < n;i++){
        int u,v;
        cin >> u >> v;
        insert(u,v);
        insert(v,u);
    }
    get_sizee(1,0);
    dfs(1,0);

    for(int i = 1; i < n - 1; i++){
        if(ans[i] == 1){
            sum++;
        }
    }
    cout << sum << endl;

    for(int i = 1; i < n - 1; i++){
        if(ans[i] == 1){
            cout << i << ' ' << n - i - 1 << endl;
        }
    }
    
    return 0;
}
