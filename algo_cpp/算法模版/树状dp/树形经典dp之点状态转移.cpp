#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005;
ll n,ans = 0,cnt = 0;

vector<ll> g[N]; //储存树

/*
考虑儿子对父亲的影响(递归)
1.儿子自己有了，父亲不用
2.儿子没有，但有孙子帮他，父亲也不用
3.儿子没有，孙子也不帮，只有父亲帮
*/

int dfs(int u,int fa){
    //初始化为必须要父亲帮
    int choose = 3;
    for(auto& i : g[u]){

        if(i != fa){
            int ret = dfs(i,u); // 看看儿子的状态来决定自己的
            //有儿子没有帮助的父亲必须帮
            if(ret == 3){
                choose = 1;
            }
            if(choose != 1 && ret == 1){
                choose = 2;
            }
        }
    }
    if(choose == 1) ans++;
    return choose;
}


int main(){

    cin >> n;
    for(int i = 1; i < n; i++){
        int x,y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    //1节点没有父亲设为0
    //最后返回值是什么意思呢：dfs中只有choose==1，ans才会加，如果返回1的话自己要有但dfs中加过了
    //返回2就说明儿子有了，父亲不用
    //返回3就是儿子不帮了，自己又不是1，请求父亲，但没父亲，只能到main函数里加给自己了
    if(dfs(1, 0) == 3) ans++;
    cout << ans << endl;
    return 0;
}