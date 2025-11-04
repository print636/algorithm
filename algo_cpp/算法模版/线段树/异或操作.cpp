#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf = 0x3f;
const int N = 200005;
#define lc p<<1
#define rc p<<1|1
ll n,w;
char s[N];
int a[N];

/* struct node
{
    ll l,r,sum;
}tr[N*4]; */


struct node
{
    ll l,r,sum,add;
}tr[N*4];

//传递懒标记
void pushdown(ll p, int len){
    if(tr[p].add == 0) return;

    tr[lc].add ^= 1;
    tr[rc].add ^= 1;
    
    //奇数情况要细细考虑，小的给谁，大的给谁,看build函数
    tr[lc].sum = len - len/2 - tr[lc].sum;  
    tr[rc].sum = len/2 - tr[rc].sum; 
    tr[p].add = 0;
}

void pushup(ll p){
    tr[p].sum = tr[lc].sum+tr[rc].sum;
}

//参数的l,r是区间端点
void build(ll p,ll l,ll r){
    tr[p] = {l,r,a[l],0};
    if(l == r) return;
    //假如为[1,5],lc分配到了[1,3]，更大，所以算长度一半时大的要分给左子树
    ll m = (l+r)>>1;
    build(lc,l,m);
    build(rc,m+1,r);
    pushup(p);
}

/* //x位置点增加val
void update(ll p,ll x,ll val){
    //找到了
    if(tr[p].l == x && tr[p].r == x){ 
        tr[p].sum += val;
        return;
    }
    ll m = (tr[p].l+tr[p].r)>>1;
    if(x <= m) update(lc,x,val); //x编号小往左找
    else update(rc,x,val);
    tr[p].sum = tr[lc].sum+tr[rc].sum;
}
 */

//区间查询[x,y]
ll query(ll p,ll x,ll y){
    //覆盖了就没有加多余的了
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].sum;
    pushdown(p, tr[p].r - tr[p].l + 1);
    ll m = (tr[p].l+tr[p].r)>>1;
    ll sum = 0;
    if(x <= m) sum += query(lc,x,y);
    if(y > m) sum += query(rc,x,y);
    return sum;
}



void update(ll p,ll x,ll y){
    if(x <= tr[p].l && tr[p].r <= y){
        tr[p].add ^= 1;
        tr[p].sum = tr[p].r - tr[p].l + 1 - tr[p].sum; //异或操作使得01个数相反
        return;
    }
    pushdown(p, tr[p].r - tr[p].l + 1);
    ll m = (tr[p].l+tr[p].r)>>1;
    if(x <= m) update(lc,x,y);
    if(y > m) update(rc,x,y);
    pushup(p); //更新懒标记之前的节点
}



int main(){
    cin >> n >> w;
    for(int i = 1; i <= n; i++) cin >> s[i];
    for(int i = 1; i <= n; i++) a[i] = s[i]-'0';
    build(1,1,n);
    while(w--){
        int op;
        cin >> op;
        if(op == 0){
            int x,y;
            cin >> x >> y;
            update(1,x,y);
        }
        else{
            int x,y;
            cin >> x >> y;
            cout << query(1,x,y) << endl;
        }
    }
    return 0;
}