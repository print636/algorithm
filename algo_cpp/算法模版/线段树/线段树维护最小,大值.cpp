#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 1000005;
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
    ll l,r,sum,add,minn,maxx;
}tr[N*4];

//传递懒标记
void pushdown(ll p){
    if(tr[p].add == 0) return;
    
    tr[lc].add += tr[p].add;
    tr[rc].add += tr[p].add;
    tr[lc].sum += tr[p].add*(tr[lc].r-tr[lc].l+1);
    tr[rc].sum += tr[p].add*(tr[rc].r-tr[rc].l+1);
    tr[lc].minn += tr[p].add;
    tr[rc].minn += tr[p].add;
    tr[lc].maxx += tr[p].add;
    tr[rc].maxx += tr[p].add;
    tr[p].add = 0;
}

void pushup(ll p){
    tr[p].sum = tr[lc].sum+tr[rc].sum;
    tr[p].minn = min(tr[lc].minn,tr[rc].minn);
    tr[p].maxx = max(tr[lc].maxx,tr[rc].maxx);
}

//参数的l,r是区间端点
void build(ll p,ll l,ll r){
    tr[p] = {l,r,a[l],0,a[l],a[l]};
    if(l == r) return;
    //假如为[1,5],lc分配到了[1,3]，更大，所以算长度一半时大的要分给左子树
    ll m = (l+r)>>1;
    build(lc,l,m);
    build(rc,m+1,r);
    pushup(p);
}

//区间查询[x,y]
ll query(ll p,ll x,ll y){
    //覆盖了就没有加多余的了
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].sum;
    pushdown(p);
    ll m = (tr[p].l+tr[p].r)>>1;
    ll sum = 0;
    if(x <= m) sum += query(lc,x,y);
    if(y > m) sum += query(rc,x,y);
    return sum;
}

ll query_min(ll p,ll x,ll y){
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].minn;
    pushdown(p);
    ll m = (tr[p].l+tr[p].r)>>1;
    ll retmin = infl;
    if(x <= m) retmin = min(retmin,query_min(lc,x,y));
    if(y > m) retmin = min(retmin,query_min(rc,x,y));
    return retmin;
}

ll query_max(ll p,ll x,ll y){
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].maxx;
    pushdown(p);
    ll m = (tr[p].l+tr[p].r)>>1;
    ll retmax = 0;
    if(x <= m) retmax = max(retmax,query_max(lc,x,y));
    if(y > m) retmax = max(retmax,query_max(rc,x,y));
    return retmax;
}



void update(ll p,ll x,ll y,ll w){
    if(x <= tr[p].l && tr[p].r <= y){
        tr[p].add += w;
        tr[p].minn += w;
        tr[p].maxx += w;
        tr[p].sum += (tr[p].r-tr[p].l+1)*w;
        return;
    }
    pushdown(p);
    ll m = (tr[p].l+tr[p].r)>>1;
    if(x <= m) update(lc,x,y,w);
    if(y > m) update(rc,x,y,w);
    pushup(p); //更新懒标记之前的节点
}


int main(){
    ll c;
    cin >> n >> w >> c;
    for(int i = 1; i <= n;i++) cin >> a[i];
    build(1,1,n);
    bool falg = false;
    for(int i = 1; i <= n-w+1; i++){
        if(query_max(1,i,i+w-1) - query_min(1,i,i+w-1) <= c){
            cout << i << endl;
            falg = true;
        }
    }
    if(!falg) cout << "NONE" << endl;
    return 0;
}