#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 100005;
int c[100005];
int from,to;
string a;

ll qpow(ll a,ll b){
    ll ret = 1;
    while(b){
        if(b&1) ret *= a;
        a *= a;
        b >>= 1;
    }
    return ret;
}
int e;
int main(){
    cin >> from;
    cin >> a;
    cin >> to;

    int sum = 0;

    for(int x = 0; x < (int)a.size(); x++){
        if(a[x] < 'A'){
            e = qpow(from, a.size() - x - 1);
            e *= (a[x] - '0');
            sum += e;
        }
        else{
            e = qpow(from, a.size() - x - 1);
            e *= (a[x] - 'A' + 10);
            sum += e;
        }
    }
    int t = 0;
    while(sum > 0){
        c[t++] = sum % to;
        sum /= to;
    }
    for(int x = t-1; x >= 0; x--){
        if(c[x] >= 10) printf("%c", c[x] + 'A' - 10);
        else printf("%d", c[x]);
    }

    return 0;
}