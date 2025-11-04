//分治模版较长比较难写，但套用之后只需灵活改变一些数据大小或calc逻辑就行，很方便
/*
目前解决：
1.树中是否存在为k的路径
2.树中长度为k的路径有多少
*/



#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,m,k;
int query[105],sizee[10005],vis[10005];
int ans;
int maxp[10005]; // 表示删除此节点后产生最大子树的大小
bool judge[100000005]; //判断到根距离i的路径是否存在

int head[20005] = {0};
struct edge{
    int v,dis,next;
}e[20005];
int cnt = 0;

void insert(int u,int v,int dis){
    e[++cnt].v = v;
    e[cnt].dis = dis;
    e[cnt].next = head[u];
    head[u] = cnt;
}

int sum = 0, rt = 0;

//找重心
void getrt(int u,int fa){
    sizee[u] = 1; 
    maxp[u] = 0;
    for(int i = head[u]; i; i = e[i].next){
        int v = e[i].v;
        if(v == fa || vis[v]) continue;
        getrt(v,u);
        sizee[u] += sizee[v];
        maxp[u] = max(maxp[u],sizee[v]);
    }
    maxp[u] = max(maxp[u],sum - sizee[u]); //这是考虑父节点的树的大小，也要比较
    if(maxp[u] < maxp[rt]) rt = u;
}

//dis储存节点u到根节点(重心)rt的路径长度
//u到v路径即为dis[u] + dis[v]
//rem储存以i为根的树中每个节点到rt的dis
int dis[10005],rem[10005];

void getdis(int u, int fa){
    //注意rem[0]保存的是这个数组的大小,也可以另外用个cnt计数
    rem[++rem[0]] = dis[u]; //刚开始是自己
    for(int i = head[u]; i; i = e[i].next){
        int v = e[i].v;
        if(v == fa || vis[v]) continue;
        dis[v] = dis[u] + e[i].dis;
        getdis(v,u);
    }
}

int test[10000001];
int q[100005];  //清理用
//根据题目构造
void calc(int u){
    int p = 0;
    for(int i = head[u]; i; i = e[i].next){
        int v = e[i].v;
        if(vis[v]) continue;
        rem[0] = 0;
        dis[v] = e[i].dis;
        getdis(v,u); //处理每个子树的dis,注意这里是第一次调用getdis哦

        for(int j = rem[0]; j; --j){  // 遍历当前子树dis
            for(int k = 1; k <= m; k++){  //遍历询问
                if(query[k] >= rem[j]){
                    test[k] |= judge[query[k] - rem[j]]; //这里只考虑经过了重心的
                                                         //没经过的分治解决了
                }
            }
        }
        //judge保存出现过的dis
        for(int j = rem[0]; j; j--){
            q[++p] = rem[j];
            judge[rem[j]] = 1;
        }
    }
    //清空judge，数组太大用memset会超时
    for(int i = 1; i <= p; i++){
        judge[q[i]] = 0;
    }

}


void solve(int u){
    vis[u] = 1;  //注意这里是唯一改变visit的地方，原因：分治后就不能经过了(不吃回头草)

    judge[0] = 1;   //这个好理解

    calc(u); //处理以u为根的子树
    //开始分治
    for(int i = head[u]; i; i = e[i].next){
        int v = e[i].v;
        if(vis[v]) continue;

        sum = sizee[v]; //sum为以v为根的子树大小,找子树重心要用

        //又要重新找子树重心了
        rt = 0;
        maxp[rt] = n;
        getrt(v,0); 
        //递归
        solve(rt);
    }

}


int main(){
    cin >> n >> m;
    for(int i = 1; i < n; i++){
        int u,v,dis;
        scanf("%d%d%d",&u,&v,&dis);
        insert(u,v,dis);
        insert(v,u,dis);
    }
    //先把询问的储存起来
    for(int i = 1; i <= m; i++){
        cin >> query[i];
    }

    //找重心
    maxp[rt] = n; //初始化为点的总数
    sum = n; 
    //从1点开始，1没有父节点传入0
    getrt(1,0);
    
    //主体函数(分治)
    solve(rt);

    for(int i = 1; i <= m; i++){
        if(test[i]) cout << "AYE" << endl;
        else cout << "NAY" << endl;
    }
    return 0;
}