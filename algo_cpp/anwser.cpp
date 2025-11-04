#include<bits/stdc++.h>
using namespace std;
#define ll long long
void solve(ll n,ll a,ll A,ll B,ll C,ll P);
int main() {
    ll T;
    scanf("%lld",&T);
    for(ll i=0;i<T;i++)
    {
        ll n,a,A,B,C,P;
        scanf("%lld%lld%lld%lld%lld%lld",&n,&a,&A,&B,&C,&P);
        solve(n,a,A,B,C,P);
    }
    return 0;
}
void solve(ll n,ll a,ll A,ll B,ll C,ll P)
{
    vector<ll> res;
    for(ll i=1;i<=n;i++)
    {
      a=(A*a%P*a%P+B*a%P+C%P)%P;
      if(find(res.begin(),res.end(),a)!=res.end())
      {
         puts("Repetitive");
         return;
      }else
      {
         res.push_back(a);
      }
    }
    puts("Different");
}