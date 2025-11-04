#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 2e5 + 10;
const int M = 6e5 + 10;


int dfn[N];
int low[N];
int isinstack[N];
stack<int> st;
int times = 0;
int numb = 0;
int b1[N];
int nums[N];
vector<int> g[N];

void tarjan(int x){
    dfn[x] = low[x] = ++times;
    isinstack[x] = 1;
    st.push(x);
    for(auto& i : g[x]){
        if(dfn[i] == 0){
            tarjan(i);
            //继承更晚的节点
            low[x] = min(low[x],low[i]);
        }
        else if(isinstack[i] == 1){
            //继承完之后还要看看自己是否可以连更早的
            low[x] = min(low[x],dfn[i]);
        }
    }

    //说明已经回不去了
    if(low[x] == dfn[x]){

        //第几个强连通分量
        numb++;
        int p;
        do{
            p = st.top();st.pop();
            isinstack[p] = 0;
            b1[p] = numb; //该节点属于第几个强连通分量
            nums[numb]++; //这个分量有几个点
        }while(x != p);

    }
}








for(int i = 1; i <= n; i++){
    //从未访问的要访问
    if(dfn[i] == 0){
        tarjan(i);
    }
}

