#include<bits/stdc++.h>
using namespace std;
typedef long long ll;


//ax % m == b % m;
//把同余方程转化为不定方程
/*
ax = m(-y) + b;
ax + my = b;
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
    cin >> a >> b >> c;
    int d= exgcd(a,b,x,y); //返回最大公约数
    if(c % d == 0){
        pritnf("%d %d", c/d * x, c/d * y); //一组整数解
    }
    else cout << "none" << endl;

    return 0;
}