#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 1e5 + 10;
const ll mod1 = 39989;
const ll mod2 = 1e9;
const double eps = 1e-9;
ll lstans;

typedef pair<double, int> pdi;

int cmp(double x, double y){
    if(x - y > eps) return 1;
    if(y - x > eps) return -1;
    return 0;
}

//线段的斜率和截距
struct line{
    double k,b;
}p[N];

int s[2 * N]; //线段树
int cnt;

double calc(int id, int d){
    return p[id].b + p[id].k * d;
}

void add(int x1, int y1, int x2, int y2){
    cnt++;
    //特判直线斜率不存在的情况
    if(x1 == x2){
        p[cnt].k = 0, p[cnt].b = max(y1,y2);
    }
    else{
        p[cnt].k = 1.0 * (y2 - y1) / (x2 - x1);
        p[cnt].b = y1 - p[cnt].k * x1;
    } 
}

//对覆盖到的区间进行修改
void pushdown(int root, int cl, int cr, int u){
    //先拿到当前区间的最优线段,利用引用便于修改
    int &v = s[root], mid = (cl + cr) >> 1;

    int bmid = cmp(calc(u,mid),calc(v,mid));
    //中点处u大于v  或  u等于v但u序号比v小就交换
    if(bmid == 1 || (!bmid && u < v)) swap(u,v);
    
    int bl = cmp(calc(u,cl),calc(v,cl));
    int br = cmp(calc(u,cr),calc(v,cr));
    //同理左右哪边大，大的一边就向下更新
    if(bl == 1 || (!bl && u < v)) pushdown(root << 1,cl,mid,u);
    if(br == 1 || (!br && u < v)) pushdown(root << 1 | 1,mid + 1,cr,u);
}

//根，当前右边界，当前左边界，要更新的右边界，要更新的左边界，线段编号(斜率等信息)
void update(int root ,int cl, int cr, int l, int r, int u){
    //定位到了线段完全覆盖的区间
    if(l <= cl && cr <= r){
        pushdown(root,cl,cr,u);
        return;
    }
    int mid = (cl + cr) >> 1;
    if(l <= mid) update(root << 1,cl,mid,l,r,u);
    if(r > mid) update(root << 1 | 1,mid + 1,cr,l,r,u);
}

//pdi的第一个double变量是y的最优值，第二个int变量是线段编号
pdi pmax(pdi x, pdi y){
    if(cmp(x.first, y.first) == -1) return y;
    else if(cmp(x.first, y.first) == 1) return x;
    else return x.second < y.second ? x : y;
}

//根，当前左边界，当前右边界，要查询的点
pdi query(int root, int l, int r, int d){
    //超边界了
    if(r < d || d < l) return {0,0};
    int mid = (l + r) >> 1;

    double res = calc(s[root],d);
    if(l == r) return {res, s[root]};
    
    //返回路径上的最大值
    return pmax({res,s[root]},pmax(query(root << 1,l,mid,d),query(root << 1 | 1,mid + 1,r,d)));
}

int main(){
    int tt;
    cin >> tt;
    lstans = 0;
    while(tt--){
        int op;
        cin >> op;
        if(op == 1){
            int x1,y1,x2,y2;
            cin >> x1 >> y1 >> x2 >> y2;
            x1 = (x1 + lstans - 1 + mod1) % mod1 + 1;
            x2 = (x2 + lstans - 1 + mod1) % mod1 + 1;
            y1 = (y1 + lstans - 1 + mod2) % mod2 + 1;
            y2 = (y2 + lstans - 1 + mod2) % mod2 + 1;
            
            //保证x1 <= x2
            if(x1 > x2) swap(x1,x2),swap(y1,y2);
            add(x1,y1,x2,y2);
            update(1,1,mod1,x1,x2,cnt);
        }
        else{
            int x;
            cin >> x;
            x = (x + lstans - 1 + mod1) % mod1 + 1;
            //更新lstans
            cout << (lstans = query(1,1,mod1,x).second) << endl;
        }
    }
    
    return 0;
}

