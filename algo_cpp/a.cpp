#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 1e4 + 10;
const ll mod = 998255343;
ll n,m;
ll a[N];
vector<int> v[N];
vector<int> ans;

void dfs(int u){
    for(auto val : v[u]){

    }
}

int main(){
    cin >> n;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
        v[a[i]].push_back(i);
    }
    for(int i = 1; i <= n; i++){
        if(!v[i].size()){
            dfs(i);
        }
       
    }
    
    return 0;
}

