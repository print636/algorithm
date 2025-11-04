#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 2e5 + 10;
int n,m;
struct p{
    int a,b,c,cnt,ans;
}e[N],e2[N]; //去重用
int pos;
int c[N],ans[N];

int lowbit(int x){
    return x & -x;
}

void add(int x,int v){
    for(int i = x;i <= m;i += lowbit(i)){
        c[i] += v;
    }
}

int ask(int x){
    int res = 0;
    for(int i = x;i > 0;i -= lowbit(i)){
        res += c[i];
    }
    return res;
}

void cdq(int l, int r){
    if(l == r) return;
    int mid = (l + r) >> 1;
    cdq(l,mid);
    cdq(mid + 1,r);
    //左右排序
    sort(e2 + l,e2 + mid + 1,[](p x,p y){
        if(x.b == y.b){
            return x.c < y.c;
        }else{
            return x.b < y.b;
        }
    });
    sort(e2 + mid + 1,e2 + r + 1,[](p x,p y){
        if(x.b == y.b){
            return x.c < y.c;
        }else{
            return x.b < y.b;
        }
    });
    
    //计算左对右的贡献
    int j = l;
    for(int i = mid + 1; i <= r; i++){
        while(e2[i].b >= e2[j].b && j <= mid){
            add(e2[j].c,e2[j].cnt);
            j++;
        }
        //查询的是严格小于的,没有算等于的
        e2[i].ans += ask(e2[i].c);
    }
    //清空树状数组
    for(int i = l; i < j; i++){
        add(e2[i].c,-e2[i].cnt);
    }
}

int main(){
    cin >> n >> m;
    for(int i = 1;i <= n;i++){
        cin >> e[i].a >> e[i].b >> e[i].c;
    }
    sort(e + 1,e + n + 1,[](p x,p y){
        if(x.a == y.a){
            if(x.b == y.b){
                return x.c < y.c;
            }
            return x.b < y.b;
        }
        return x.a < y.a; 
    });

    //去重
    int t = 0;
    for(int i = 1; i <= n; i++){
        t++;
        if(e[i].a != e[i + 1].a || e[i].b != e[i + 1].b || e[i].c != e[i + 1].c){
            pos++;
            e2[pos] = e[i];
            e2[pos].cnt = t;
            t = 0;
        }
    }

    cdq(1,pos);

    //因为重复的也算,所以ans的下标为e2[i].ans+e2[i].cnt-1

    for(int i = 1; i <= pos; i++){    
        ans[e2[i].ans+e2[i].cnt-1] += e2[i].cnt;
    }

    for(int i = 0; i < n; i++){
        cout << ans[i] << endl;
    }

    return 0;
}