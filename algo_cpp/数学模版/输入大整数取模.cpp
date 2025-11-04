#include<bits/stdc++.h>
#include <numeric> 
typedef long long ll;
using namespace std;
const int N = 1e5+10;
const int mod = 10007;
char s[510];
int main(){
    scanf("%s", s); //这里读的是大整数
    int n = 0;
    int len = strlen(s);
    //从高位到低位
    for(int i = 0; i < len; i++){
        n = (n*10 % p + s[i] - '0') % p;
    }
    //此时n即为大整数取模后的结果
    return 0;
}