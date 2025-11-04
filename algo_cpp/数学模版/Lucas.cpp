#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int infint = 1061109567;
const ll mod = 1e9 + 7;
const int N = 1e5 + 10;
ll n,m,p;
ll f[N];
ll g[N];

ll qpow(ll a,ll b,ll p){
    ll res = 1;
    while(b){
        if(b & 1) res = res * a % p;
        a = a * a % p;
        b >>= 1;
    }
    return res;
}

void init(ll p){
    f[0] = g[0] = 1;
    for(int i = 1; i <= p; i++){
        f[i] = f[i - 1] * i % p;
        g[i] = g[i-1] * qpow(i,p - 2,p) % p;
    }
}

ll getC(int n, int m, int p){
    if(m > n) return 0;
    return f[n] * g[m] * g[n-m] % p;
}

ll lucas(ll n, ll m, int p){
    if(m == 0) return 1;
    return lucas(n/p, m/p, p) * getC(n%p, m%p, p) % p;
}   

int main(){
    int T;
    cin >> T;
    while(T--){
        cin >> n >> m >> p;
        init(p);
        cout << lucas(n + m, n, p) << endl;
    }
    
  
    return 0;
}
