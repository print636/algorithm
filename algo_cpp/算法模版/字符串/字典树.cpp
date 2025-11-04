#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e5 + 10;
int n,m;
char s[N];
int ch[N][26], cnt[N],idx;

void insert(char *s){
    int p = 0;
    for(int i = 0; s[i]; i++){
        int j = s[i] - 'a';
        if(!ch[p][j]) ch[p][j] = ++idx;
        p = ch[p][j];
    }
    cnt[p]++:
}

int query(char *s){
    int p = 0;
    for(int i = 0; s[i]; i++){
        int j = s[i] - 'a';
        if(!ch[p][j]) return 0;
        p = ch[p][j];
    }
    return cnt[p];
}

int main(){


    return 0;
}