#include<bits/stdc++.h>
#include"candy.h"
using namespace std;
using ll=long long;
long long min_operations(int n,int m,vector<int>k,vector<vector<int>>a){
    vector<vector<ll>>P(m,vector<ll>(n));
    vector<int>cnt(m+1);
    for(int i=0;i<n;i++){
        fill(cnt.begin(),cnt.end(),0);
        for(int x:a[i]) cnt[x]++;
        ll cur=0;
        for(int y=0;y<m;y++){
            cur+=(ll)cnt[y]*(1ll<<y);
            P[y][i]=cur;
        }
    }
    ll ans=0;
    for(int y=0;y<m;y++){
        auto &v=P[y];
        nth_element(v.begin(),v.begin()+n/2,v.end());
        ll med=v[n/2];
        ll sum=0;
        for(ll x:v)sum+=llabs(x-med);
        ans+=sum/(1ll<<(y+1));
    }
    return ans;
}
