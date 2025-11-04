#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

//求ax + by = gcd(a,b)的一组整数解

int gcd(int a, int b){
    if(b == 0) return a;
    return gcd(b,a % b);
}

//求特解(x0,y0)
//不定方程（c/gcd * x, c/gcd * y)
//时间复杂度logn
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
    cin >> a >> b >> c;
    int d= exgcd(a,b,x,y); //返回最大公约数
    if(c % d == 0){
        pritnf("%d %d", c/d * x, c/d * y);
    }
    else cout << "none" << endl;

    return 0;
}