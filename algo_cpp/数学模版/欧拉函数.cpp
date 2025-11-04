#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

//欧拉函数性质
/*
1.f(p) = p-1;
2.f(pow(p,k)) = (p-1) * pow(p, k-1);
3.gcd(m,n) = 1, f(m*n) = f(m)*f(n);

*/
const int N = 1e6+10;
int p[N]; //保存目前有哪些质数
int vis[N];
int cnt = 0;
int phi[N]; //1到n有几个质数

//复杂度O(N)
void get_eular(int n){
    phi[1] = 1;
    for(int i = 2; i <= n; i++){
        if(!vis[i]){
            p[cnt++] = i;
            phi[i] = i-1;
        }
        for(int j = 0; p[j]*i <= n; j++){
            int m = p[j]*i;
            vis[m] = 1;
            if(i % p[j] == 0){
                phi[m] = phi[i] * p[j];
                break;
            }
            else{
                phi[m] = phi[i] * (p[j]-1);
            }
        }
    }
    
}

//欧拉筛
/* bool isprime[N];
int prime[N];
int n;
int cnt;
void euler(){
    memset(isprime,true,sizeof(isprime));
    isprime[1] = false;
    for(int i = 2; i <= n; i++){
        if(isprime[i]){
            prime[++cnt] = i;
        }
        for(int j = 1; j <= cnt && i * prime[j] <= n; j++){
            isprime[i * prime[j]] = false;
            if(i % prime[j] == 0) break;
        }
    }
} */

//对求一个值的欧拉函数
//时间复杂度:根号x
int get_phi(int x){
    int res = x;
    for(int i = 2; i*i <= x; i++){
        if(x % i == 0){
            res = res / i * (i-1);
            while(x % i == 0) x /= i;
        }
    }
    if(x > 1) res = res / x * (x-1);
    return res;

}

int main()
{
	cout << get_phi(100) << endl;

	return 0;
}


/*
超大数（字符串）取模
int depow(int ph){
    int b = 0;
    //从高位到低位
    for(int i = 0; s[i]; i++){
        b = b * 10 + (s[i] - '0);
        if(b >= ph) flag = 1, b %= ph;
    }
    //最后要加模
    if(falg) b += ph;
    return b;
}


*/