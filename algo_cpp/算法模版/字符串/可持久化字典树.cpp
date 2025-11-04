#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 6e5 + 10;
int n,m;
int a[N];
int s[N];
int ch[N*25][2];
int ver[N*25]; //储存每个节点的版本号,防止查[l,r]区间时走到l-1版本的节点
int root[N];
int idx;
int len = 23; //数据范围为1e7最多右移23位

//x为当前版本根,y为前一版本根
void insert(int x, int y, int i){
    ver[x] = i;
    //高位到低位
    for(int k = len; k >= 0; k--){
        int c = (s[i]>>k) & 1;
        //不同的位就不用管了，直接继承上一版本的   
        ch[x][!c] = ch[y][!c];
        ch[x][c] = ++idx;
        //这里x,y走的方向要一样
        x = ch[x][c];
        y = ch[y][c];
        ver[x] = i;
    }
}

int query(int x, int L, int v){
    int res = 0;
    for(int k = len; k >= 0; k--){
        int c = (v>>k) & 1;
        if(ver[ch[x][!c]] >= L){
            x = ch[x][!c], res += (1<<k);
        }
        else{
            x = ch[x][c];
        }
    }
    return res;
}

//返回区间[l,r]内与v异或的值最大的版本号
int queryidx(int x, int L, int v){
    int res = 0;
    for(int k = len; k >= 0; k--){
        int c = (v>>k) & 1;
        if(ver[ch[x][!c]] >= L){
            x = ch[x][!c], res += (1<<k);
        }
        else{
            x = ch[x][c];
        }
    }
    return ver[x];
}

int main(){
    ver[0] = -1;
    root[0] = ++idx;
    insert(root[0],0,0);
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        int x;
        cin >> x;
        s[i] = s[i-1] ^ x;
        root[i] = ++idx;
        insert(root[i],root[i-1],i);
    }

    while(m--){
        char opt;
        cin >> opt;
        if(opt == 'A'){
            int x;
            cin >> x;
            n++;
            s[n] = s[n-1] ^ x;
            root[n] = ++idx;
            insert(root[n],root[n-1],n);
        }
        else if(opt == 'Q'){
            int l,r,x;
            cin >> l >> r >> x;
            for(int i = 1; i <= n; i++){
                cout << s[i] << " ";
            }
            cout << endl;
            cout << (s[n] ^ x) << endl;
            cout << queryidx(root[r-1],l-1,s[n] ^ x) << endl;
            cout << query(root[r-1],l-1,s[n] ^ x) << endl;
        }
    }

    return 0;
}