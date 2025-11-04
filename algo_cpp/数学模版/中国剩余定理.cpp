#include<bits/stdc++.h>
#include <numeric> 
typedef long long ll;
using namespace std;
const int N = 1e5+10;
ll r[N];
ll m[N];
int n;

//计算所有模数的积M
//2.计算第i个方程的ci=M/mi;
//3.求ci逆元ci-1, 
//4.x = 求和ri * ci * ci-1 mod M

ll exgcd(ll a,ll b,ll &x,ll &y){
    if(b == 0) {x=1,y=0; return a;}
    ll d,x1,y1;
    d = exgcd(b,a%b,x1,y1);
    x = y1, y = x1 - y1*(a/b);
    return d;
}

ll CRT(ll m[], ll r[]){
    ll M = 1, ans = 0;
    for(int i = 1; i <= n; i++){
        M = M * m[i];
    }
    for(int i = 1; i <= n; i++){
        ll c = M/m[i], x, y;
        //逆元为x,用了引用返回
        exgcd(c, m[i], x, y);
        ans = (ans + r[i] * c * x % M) % M;
    }
    return (ans % M + M) % M;
}


int main(){
    cin >> n;
    for(int i = 1; i <= n; i++){
        cin >> m[i] >> r[i];
    }

    cout << CRT(m, r) << endl;

    return 0;
}