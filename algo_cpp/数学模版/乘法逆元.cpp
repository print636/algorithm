#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

/*
a与m互质时， ax % m == 1;
求a的乘法逆元x , (0 < x < m)
*/

/*
等价变形: ax + my = 1;
ax + my = gcd(a,m) 的解x  因为a和m互质，所以gcd(a,m) == 1;
(x % m + m) % m即答案
*/
int exgcd(int a, int b, int &x, int &y){
    if(b == 0){
        x = 1;
        y = 0;
        return a;
    }
    int x1,y1,d;
    d = exgcd(b, a%b, x1, y1); //返回最大公约数
    x = y1, y = x1 - a/b * y1;
    return d;
}

int main(){
    //求ax+by = c的一组整数解
    //1.若g(a,b) | c ,有，反之则无
    int a,b,c,x,y;
    cin >> a >> m;
    int d= exgcd(a,m,x,y); //返回最大公约数

    //返回的x,y可能为负值
    //所以要模后加模
    printf("%d", (x % m + m) % m);
    return 0;
}