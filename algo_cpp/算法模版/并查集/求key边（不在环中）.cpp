#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5005;
int n = 0,ans = 0;
int m = 0,times = 0;
vector<int> g[N];
int dfn[N];
int low[N];
int nums[N];

struct edge{
    int from,to;
}edges[N];

bool cmp(const edge &a,const edge &b){
    if(a.from != b.from) return a.from < b.from;
    return a.to < b.to;
}

void insert(int u, int v){
    edges[ans].from = min(u,v);
    edges[ans].to = max(u,v);
    ans++;
}

//求割边：low[child] > dfn[father]

void tarjan(int cur, int fa){
    dfn[cur] = ++times;
    low[cur] = dfn[cur];
    for(auto& child : g[cur]){
        //已经拜访的节点但不是父节点
        if(dfn[child] && child != fa){
            low[cur] = min(low[cur], dfn[child]);
        }
        if(!dfn[child]){
            tarjan(child,cur);
            //大于说明child要往上走必须经过cur
            if(dfn[cur] < low[child]){
                insert(cur, child);
            }
            //可能通过子节点可以访问到更前的
            low[cur] = min(low[cur], low[child]);
        }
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


int main(){

    n = read(), m = read();
    for(int i = 0; i < m; i++){
        int a, b;
        a = read(), b = read();
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for(int i = 1; i <= n; i++){
        if(dfn[i] == 0){
            tarjan(i,i);
        }
    }
    sort(edges, edges+ans, cmp);
    for(int i = 0; i < ans; i++){
        cout << edges[i].from << " " << edges[i].to << endl;
    }

    return 0;
}