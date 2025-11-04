#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 50005;
int n,m;

//建两颗树维护最大最小值
int a[N];
int maxx[N];
int minn[N];

int lowbit(int x){
    return x & (-x);
}

void change(int x, int k){
    while(x <= n) maxx[x] = max(maxx[x],k), minn[x] = min(minn[x],k), x += lowbit(x);
}

//类似于线段树（先学了，但不熟练）
//把一个区间分成两个区间，若左区间的数的个数a大于等于k(假设要找第k小的数)，则答案在左区间
//否则答案为右区间的第k-a小的数（减去了右区间的个数）
//树状数组也是一样的，不过把二分区间的方式转化为了减一个lowbit
int findmax(int l, int r){

    if(r > l){
        if(r - lowbit(r) > l) return max(maxx[r], findmax(l, r-lowbit(r))); //这个是正常的递归
        else return max(a[r], findmax(l, r-1)); //不满足条件时说明r子树在l子树的内部，如果取maxx[l]则会多出r前面的一些数
    }                                           //所以此时只需剥离出a[l]求[r,l-1]的最大值，然后后面也是不断减一遍历完当前的l树
    return a[l];
    //相等时直接返回a[l]或a[r]，为什么又不用maxx是因为maxx是包含的了这个数和前面的一些数，而我们只需要这一个数（端点）
}

//同理
int findmin(int l, int r){
    if(r > l){
        if(r - lowbit(r) - l > 0) return min(minn[r], findmin(l, r-lowbit(r)));
        else return min(a[r], findmin(l, r-1));
    }
    return a[l];
}


int main(){
    memset(maxx,0,sizeof(maxx));
    memset(minn,inf,sizeof(minn));
    cin >> n >> m;
    for(int i = 1;i <= n;i++){
        scanf("%d", &a[i]);
        change(i, a[i]);
    }
    for(int i = 1; i <= m; i++){
        int l,r;
        scanf("%d%d", &l, &r);
        cout << findmax(l,r) - findmin(l,r) << endl;
    }


    return 0;
}

