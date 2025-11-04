
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 1e4 + 10;
int n,m;
int a[N],b[N];

//2-SAT问题

vector<int> e[N];

int dfn[N];
int low[N];
int isinstack[N];
stack<int> st;
int times = 0;
int numb = 0;
int fa[N];
int nums[N];

void tarjan(int x){
    dfn[x] = low[x] = ++times;
    isinstack[x] = 1;
    st.push(x);
    for(auto& i : e[x]){
        if(dfn[i] == 0){
            tarjan(i);
            //继承更晚的节点
            low[x] = min(low[x],low[i]);
        }
        else if(isinstack[i] == 1){
            //继承完之后还要看看自己是否可以连更早的
            low[x] = min(low[x],dfn[i]);
        }
    }

    //说明已经回不去了
    if(low[x] == dfn[x]){

        //第几个强连通分量
        numb++;
        int p;
        do{
            p = st.top();st.pop();
            isinstack[p] = 0;
            fa[p] = numb; //该节点属于第几个强连通分量
            nums[numb]++; //这个分量有几个点
        }while(x != p);

    }
}


void init(){
    for(int i = 1; i <= 2 * n; i++){
        e[i].clear();
        dfn[i] = low[i] = 0;
        isinstack[i] = 0;
    }
    times = numb = 0;
    memset(fa,0,sizeof(fa));
    memset(nums,0,sizeof(nums));

}

int check(int mid){
    init();
    for(int i = 1; i <= n; i++){
        for(int j = i + 1; j <= n; j++){
            if(a[i]-mid < a[j] && a[j] < a[i] + mid){
                e[i].push_back(j+n);
                e[j].push_back(i+n);
            }
            if(b[i]-mid < b[j] && b[j] < b[i] + mid){
                e[i+n].push_back(j);
                e[j+n].push_back(i); 
            }
            if(a[i]-mid < b[j] && b[j] < a[i] + mid){
                e[i].push_back(j);
                e[j+n].push_back(i+n);
            }
            if(b[i]-mid < a[j] && a[j] < b[i] + mid){
                e[i+n].push_back(j+n);
                e[j].push_back(i);
            }
        }
    }

    for(int i = 1; i <= 2 * n; i++){
        if(!dfn[i]){
            tarjan(i);
        }
    }

    for(int i = 1; i <= 2 * n; i++){
        if(!dfn[i]){
            tarjan(i);
        }
    }

    for(int i = 1; i <= n; i++){
        if(fa[i] == fa[i+n])
        return false;
    }
    return true;

}

int main(){
    cin >> n;
    for(int i = 1; i <= n; i++){
        cin >> a[i] >> b[i];
    }

    int l = 0, r = 1e9;
    int ans = 0;
    while(l <= r){
        int mid = (l + r) >> 1;
        
        if(check(mid)){
            l = mid + 1;
            ans = mid;
        }
        else{
            r = mid - 1;
        }
    }

    cout << ans << endl;

    return 0;
}

