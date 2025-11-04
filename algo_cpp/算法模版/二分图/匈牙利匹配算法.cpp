//ʱ�䣺n * m

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,m,k;
const int N = 1e5 + 10;

struct node{
	int u, v;
}nodes[N];

int head[N],tot=0;
int vis[N];
int to[N];
int ans = 0;

void add(int x,int y){
	nodes[++tot].u = head[x];
	nodes[tot].v = y;
	head[x] = tot;
}

bool find(int x){
	for(int i = head[x]; i; i=nodes[i].u){
		int v = nodes[i].v;
		if(!vis[v]){
			vis[v] = 1;
			if(!to[v] || find(to[v]) == 1){
				to[v] = x;
				return 1;
			}
		}
	}
    return 0;
}

int main(){
	cin >> n >> m;
    int x, y;
	for(int i = 1;i <= m;i++){
		cin >> x >> y;
		add(i,x);
		add(i,y);
	}

	for(int i = 1;i <= m; i++){
		memset(vis, 0, sizeof(vis));
		if(find(i) == 1){
			ans++;
		}
		else{
			break;
		}
	}

	cout << ans << endl;
	
	return 0;
}