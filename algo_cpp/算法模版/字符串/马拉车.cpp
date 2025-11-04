#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
#define inf 0x3fffffff
const int N = 2e7 + 10;
const int mod = 10007;
int n,m,k;
char a[N];
char s[N<<1];
int d[N<<1];

void get_d(char* s, int n){
    d[1] = 1;
    int l = 1;
    int r = 1;
    for(int i = 2; i <= n; i++){
        if(i <= r) d[i] = min(d[r-i+l], r-i+1);//一个是对称点的大小，一个是目前总蘑菇的边界
        while(s[i-d[i]] == s[i+d[i]]) d[i]++;
        if(i + d[i] - 1 > r) l = i-d[i]+1, r = i+d[i]-1;
    }
}

int main(){
    scanf("%s", a+1);
    int n = strlen(a+1);
    int idx = 0;
    //处理原子串使回文串必为奇数长
    s[0] = '$', s[++idx] = '#';
    for(int i = 1; i <= n; i++){
        s[++idx] = a[i];
        s[++idx] = '#';
    }
    n = idx;
    get_d(s,n);
    int maxx = 0;
    for(int i = 1; i <= n; i++){
        maxx = max(maxx, d[i]);
    }
    int ans = maxx - 1;
    cout << ans << endl;
    return 0;
}








