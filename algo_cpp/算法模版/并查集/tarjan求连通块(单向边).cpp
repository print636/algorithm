#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 205;
int n = 0,times = 0,ans = 0;
int numb = 0;
int ru[N]; //一个强连通分量的入度的总数，不为0说明有其它分量相连，是连通的，但不互通
int b1[N];
vector<int> g[N];
int dfn[N];
int low[N];
int isinstack[N];
int nums[N];
stack<int> st;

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


inline int read()//快读
{
	int num=0,f=1;
	char ch=getchar();

	while(!isalnum(ch))
	{
		if(ch=='-')
		{
			f=-1;
		}
		ch=getchar();
	}
	while(isalnum(ch))
	{
		num=num*10+(ch-'0');
		ch=getchar();
	}
	return num*f;
}

/*
int find(int x){
    if(x == fa[x]) return x;
    return fa[x] = find(fa[x]);
}

void merge(int x, int y)
{
    fa[find(x)] = find(y);
}
*/
/* 
问题解答方案： 求解给定的图中的入度为零
（也就是说没有办法从别的强联通分量中得到资料，但是可以给出去）
的强联通分量 */

int main(){
    n = read();
    int a = 1;
    for(int i = 1; i <= n;i++){
        while(a != 0){
            a = read();
            if(a == 0){
                continue;
            }
            g[i].push_back(a);
        }
        a = 1;
    }

    for(int i = 1; i <= n; i++){
        //从未访问的要访问
        if(dfn[i] == 0){
            tarjan(i);
        }
    }

    for(int i = 1; i <= n; i++){
        for(int j = 0; j < g[i].size(); j++){
            int next = g[i][j];
            if(b1[i] != b1[next]){
                ru[b1[next]]++; //这个分量有人进
            }
        }
    }

    for(int i = 1; i <= numb; i++){
        //统计没人进的分量的个数，即为答案
        if(ru[i] == 0){
            ans++;
        }
    }
    cout << ans;

    return 0;
}