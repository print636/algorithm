#include <stdio.h>
#include <string.h>
#include <iostream>
#include <algorithm>
#include <stack>
#include <vector>
#include <queue>
#include <set>
#include <map>
#include <string>
#include <math.h>
#include <stdlib.h>
using namespace std;
#define MOD 1000000007
typedef long long ll;
const int N = 55;

//快速幂
ll qpow(ll a,ll b){
    ll ret = 1;
    while(b){
        if(b&1) ret *= a;
        a *= a;
        b >>= 1;
    }
    return ret;
}

//快速幂取模
int qpow(int a,int b)
{
	int s=1;
	while(b>0)
	{
		if(b%2==1)
		{
			s=(s%mod)*(a%mod)%mod;
		}
		a=a*a%mod;
		b=b>>1;
	}
	return s%mod;
}

//最小公因数
ll gcd(ll a,ll b){
    while(b!=0){
        ll r = b;
        b = a % b;
        a = r;
    }
    return a;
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

//龟速乘
ll mul(ll a,ll b,ll p)
{
	ll ans=0,x=a;
	while(b!=0)
	{
		if(b&1)
		{
			ans=(ans+x)%p;
		}
		x=(x+x)%p;
		b>>=1;
	}
	return (ans%p+p)%p;
}


ll Det(ll a[][1005],int n)//生成树计数:Matrix-Tree定理
{
    ll ret=1;
    for(int i=1; i<n; i++)
    {
        for(int j=i+1; j<n; j++)
            while(a[j][i])
            {
                ll t=a[i][i]/a[j][i];
                for(int k=i; k<n; k++)
                    a[i][k]=(a[i][k]-a[j][k]*t);
                for(int k=i; k<n; k++)
                    swap(a[i][k],a[j][k]);
                ret=-ret;
            }
        if(a[i][i]==0)
            return 0;
        ret=ret*a[i][i];
    }
    if(ret<0)
        ret=-ret;
    return ret;
}

ll det(int n) //计算n-1阶行列式 
{ 
  int i , j , k ;
  ll t , ans = 1 ; 
  for(i = 0 ; i < n ; i ++) 
  { 
      for(j = i + 1 ; j < n ; j ++) 
      { 
        while(C[j][i]) 
        { 
          t = C[i][i] / C[j][i]; 
          for(k = i ; k < n ; k ++) 
          { 
             C[i][k] = (C[i][k] - C[j][k] * t % MOD + MOD) % MOD ; 
             swap(C[i][k] , C[j][k]) ; 
          } 
          ans = -ans ; 
        } 
      } 
      if(!C[i][i]) 
          return 0; 
      ans = ans * C[i][i] % MOD ; 
  } 
  return (ans + MOD) % MOD ; 
}

//kmp
int kmp(string p, string s){
    vector<int> next;
    next.push_back(0);
    for(int i = 1, j = 0; i < p.length(); i++){
        while(j > 0 && p[i] != p[j]){
            j = next[j - 1];
        }
        if(p[i] == p[j]){
            j++;
        }
        next.push_back(j);
    }

    for(int i = 0, j = 0; i < s.length(); i++){
        while(j > 0 && s[i] != p[j]){
            j = next[j - 1];
        }
        if(s[i] == p[j]){
            j++;
        }
        if(j == p.length()){
            //cout << "Found pattern at index " << i - j << endl;
            //j = next[j - 1];
            return 1;
        }
    }
    return 0;
}

//读入带多行带空格的字符串
int T;
cin >> T;
while(T--){
    int n;
    cin >> n;
    string p;
    cin >> p;
    cin.ignore();
    vector<string> v(n);
    int add = 0;
    for(int i = 0; i < n; i++){
        getline(cin, v[i]);
        istringstream is(v[i]);
        string word;
        while(is >> word){
            if(word == p){
                add += 1;
                break;
            }
        }
    }
    
    if(!add){
        cout << "Do not find" << endl << endl;
    }
    else{
        cout << add << endl << endl;
    }

}


//并查集
int find(int x){
    if(x == fa[x]) return x;
    return fa[x] = find(fa[x]);
}

void merge(int x, int y)
{
    fa[find(x)] = find(y);
}

//bfs求解最短路长度及路径模板
const int N = 2005;
char mp[N][N];
int dist[N][N]; // 记录点到终点的最短路长度
int n;
int sx,sy,tx,ty; //起点终点
int xy[4][2] = {{0,-1},{-1,0},{1,0},{0,1}};
char dir[4] = {'L','U','D','R'};

void bfs(){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            dist[i][j] = 1e9;
        }
    }
    dist[tx][ty] = 0;
    queue<pair<int,int> > q;
    pair<int,int> tmp;
    //从终点开始
    tmp.first = tx;
    tmp.second = ty; 
    q.push(t);
    while(q.size()){
        t = q.front();
        q.pop();
        for(int i = 0; i < 4; i++){
            int nx = t.first + xy[i][0];
            int ny = t.second + xy[i][1];
            if(nx >= 0 && nx < n && ny >= 0 && ny < n && dist[nx][ny] == 1e9 && mp[nx][ny] != '1'){
                dist[nx][ny] = dist[t.first][t.second] + 1;
                q.emplace(nx,ny);    
            }
        }
    }
    
}
int main(){
    //.................
    //.................
    bfs();
    cout << dist[sx][sy] << endl;
    int x = sx;
    int y = sy;
    while(x != tx || y != ty){
        for (int i = 0; i < 4; i++)
        {
            int nx = x + xy[i][0];
            int ny = y + xy[i][1];
        }
        if(nx >= 0 && nx < n && ny >= 0 && ny < n && mp[nx][ny] != '1'){
            if(dist[x][y] == dist[nx][ny] + 1){
                cout << dir[i] << " ";
                x = nx;
                y = ny;
                break;
            }
        }
        
    }


    return 0;
}


