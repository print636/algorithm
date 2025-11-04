#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 400005;
int fa[N], head[N], h[N], ans[N],E = 0;
bool e[N] = {0};
int n,m,k;

//链式前向星，用于储存边，next的用处是同一个点的所有边用“头插法”链表储存，就可以连续访问一点的所有边
struct edge{
    int from;
    int to;
    int next;
};

edge a[N];

void insert(int u, int v){
    a[E].from = u;
    a[E].to = v;
    a[E].next = head[u];
    head[u] = E;
    E++;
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

int find(int x){
    if(x == fa[x]) return x;
    return fa[x] = find(fa[x]);
}

void merge(int x, int y)
{
    fa[find(x)] = find(y);
}


int main(){
    n = read(), m = read();
    for(int i = 0; i < n; i++){
        fa[i] = i;
        head[i] = -1;
    }
    for(int i =  0; i < m; i++){
        int a = read(), b = read();
        insert(a, b);
        insert(b, a);
    }
    k = read();
    int remain = n - k;
    for(int i = 1; i <= k; i++){
        int x = read();
        e[x] = true;
        //储存打击的点
        h[i] = x;
    }

    for(int i = 0; i < 2 * m; i++){
        //如果边的两点都存在
        if(e[a[i].from] == false && e[a[i].to] == false){
            if(find(a[i].from) != find(a[i].to)){
                remain--;
                merge(a[i].from, a[i].to);
            }
        }
    }

    ans[k+1] = remain;
    //开始复原
    for(int i = k; i >= 1; i--){
        int d = h[i];
        remain++;
        e[d] = false;
        for(int j = head[d]; j != -1; j = a[j].next){
            //d复原肯定是好的了，只用判断to的点
            if(e[a[j].to] == false && find(d) != find(a[j].to)){
                remain--;
                merge(a[j].to, d); //这样可以统一以d为根节点，不用重复更改
            }
        }
        ans[i] = remain;
    }
    for(int i = 1; i <= k+1; i++){
        cout << ans[i] << endl;
    }
    return 0;
}