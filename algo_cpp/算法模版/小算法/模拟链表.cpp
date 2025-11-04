#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 1e5 + 10;
int n,q;
int h[N]; //高度
int c[N]; //顺序
int pos[N];

//模拟双向链表
int e[N];
int l[N];
int r[N];
int idx;

void init(){
    r[0] = 1;
    l[1] = 0;
    idx = 2;
}

//下标为k的节点右边插入x
//左边插入传入l[k]即可
void add(int k, int x){
    e[idx] = x;
    r[idx] = r[k];
    l[idx] = k;
    l[r[k]] = idx;
    r[k] = idx;
    idx++;
}

//删除k节点
void del(int k){
    r[l[k]] = r[k];
    l[r[k]] = l[k];
}

int main(){
    init();
    cin >> n >> q;
    int k = 0;
    for(int i = 1; i <= n; i++){
        cin >> h[i];
    }
    for(int i = 0; i < n; i++){
        cin >> c[i];
    }

    while(q--){
        init();
        ll ans = 0;
        ll tmp = 0;
        for(int i = 2; i <= n; i++){
            tmp += (h[i] - h[i-1]) * (h[i] - h[i-1]);
        }
        ans += tmp;
        int addk;
        cin >> addk;
        k = (k + addk) % n;

        for(int i = 1; i <= n; i++){
            if(i == 1){
                add(0,i);
            }         
            else{
                add(idx - 1, i);
            }  
        }


        for(int i = n-1; i >= 1; i--){
            int pos = c[(i+k) % n] + 1;
            if(l[pos] == 0){
                int posh = r[pos] - 1;
                tmp -= (h[pos-1] - h[posh]) * (h[pos-1] - h[posh]);
            }
            else if(r[pos] == 1){
                int posh = l[pos] - 1;
                tmp -= (h[pos-1] - h[posh]) * (h[pos-1] - h[posh]);
            }
            else{
                int posl = l[pos] - 1;
                int posr = r[pos] - 1;
                tmp += (h[posl] - h[posr]) * (h[posl] - h[posr]) - (h[pos-1] - h[posr]) * (h[pos-1] - h[posr]) - (h[posl] - h[pos-1]) * (h[posl] - h[pos-1]);
            }
            ans += tmp;
            del(pos);
        }
        cout << ans << endl;

    }

    return 0;
}