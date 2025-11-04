#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int infint = 1061109567;
const ll mod = 1e9 + 7;
const int N = 25;
ll n,m,h,k;
ll ans;
ll d[N];
ll inv[N];

ll getC(ll n,ll m){
    if(n < 0 || m < 0 || n < m) return 0;
    if(n % mod == 0 || m == 0) return 1;
    ll res = 1;
    for(ll i = n - m + 1; i <= n; i++){
        res *= (i % mod);
        res %= mod;
    }
    for(int i = 1; i <= m; i++){
        res *= inv[i];
        res %= mod;
    }
    return res;
}

ll qpow(ll a,ll b){
    ll res = 1;
    while(b){
        if(b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        cin >> d[i];    
    }

    for(int i = 1; i <= 20; i++){
        inv[i] = qpow(i, mod - 2);
    }

    ans = getC(n + m - 1, n - 1) % mod;

    for(int i = 1; i <= (1 << n) - 1; i++){
        ll k = n + m, p = 0;
        for(int j = 0; j < n; j++){
            if(i & (1 << j)){
                k -= d[j + 1];
                p++;
            }
        }
        k -= p + 1;
        if(p & 1) ans -= getC(k, n - 1), ans %= mod;
        else ans += getC(k, n - 1), ans %= mod;
    }
    cout << (ans + mod) % mod << endl;
  
    return 0;
}
