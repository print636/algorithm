#include<bits/stdc++.h>
#include <numeric> 
typedef long long ll;
using namespace std;
const int N = 1e5+10;
ll r[N];
ll m[N];
int n;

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

//用于解决模数不互质的情况
ll exgcd(ll a,ll b,ll &x,ll &y){
    if(b == 0) {x=1,y=0; return a;}
    ll d,x1,y1;
    d = exgcd(b,a%b,x1,y1);
    x = y1, y = x1 - a / b * y1;
    return d;
}

//本质是合并方程
ll excrt(ll m[],ll r[]){
    ll m1,m2,r1,r2,p,q;
    m1 = m[1], r1 = r[1];

    for(int i = 2; i <= n; i++){
        m2 = m[i], r2 = r[i];
        ll b = ((r2 - r1) %m2 + m2)%m2;
        ll d = exgcd(m1,m2,p,q);
        if((b%d) != 0) return -1;
        p = mul(p,b/d,m2/d);  //龟速乘优化大数相乘
        r1 = m1 * p + r1;
        m1 = m1 / d * m2;
        r1 = (r1%m1 + m1)%m1;
    }
    return r1;

}

int main(){

    cin >> n;
    for(int i = 1; i <= n; i++){
        cin >> m[i] >> r[i];
    }
    cout << excrt(m,r) << endl;
    return 0;
}
