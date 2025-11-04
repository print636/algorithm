#include<bits/stdc++.h>
#define mod 9901
using namespace std;
int a,b;
int n[100005][2] ,cnt = 0,ans = 1;

//快速幂取模
int qpow(int ml,int nl)
{
	int s=1;
	while(nl>0)
	{
		if(nl%2==1)
		{
			s=(s%mod)*(ml%mod)%mod;
		}
		ml=ml*ml%mod;
		nl=nl>>1;
	}
	return s%mod;
}

int sum(int x, int y){
    int k = 0;
    y *= b;
    //求出y的逆元
    //此时公比为1
    if(x % mod == 1){
        k = (y+1) % mod; //逆元不存在
    }

    else{
        k = (qpow(x%mod, y+1) - 1) % mod * qpow((x-1)%mod, mod-2) % mod;
    }
    return k % mod;
}

int main(){
    cin >> a >> b;
    if(a == 0){
        printf("0\n");
        return 0;
    }
    //分解质因数
    for(int i = 2; i*i <= a; i++){
        if(a % i == 0){
            cnt++;
            n[cnt][0] = i;
            n[cnt][1] = 1;
            a = a / i;
            while(a % i == 0){
                n[cnt][1]++;
                a = a / i;
            }
        }
    }
    //可能a仍是因子，如34 = 2 * 17，会留下一个大于根号的
    if(a != 1){
        cnt++;
        n[cnt][0] = a;
        n[cnt][1] = 1;
    }

    for(int i = 1; i <= cnt; i++){
        ans = ans * sum(n[i][0],n[i][1]) % mod;
    }
    printf("%d\n", (ans + mod) % mod);
    return 0;
}