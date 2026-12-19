#include<bits/stdc++.h>
#include"waiting.h"
using namespace std;
using ll=long long;
vector<ll>extra_cost(int n,int m,vector<int>d,vector<int>c,vector<int>a,vector<int>w){
    vector<ll>P(n);
    vector<char>full(n,0);
    int ptr=0;
    ll prevP=0;
    for(int i=0;i<n;i++){
        while(ptr<m&&a[ptr]<=d[i]) ptr++;
        ll Ai=ptr;
        ll cap=prevP+c[i];
        ll Pi=min(cap,Ai);
        P[i]=Pi;
        full[i]=(Pi==cap);
        prevP=Pi;
    }
    vector<ll>ans(n,0);
    for(int i=n-2;i>=0;i--){
        if(full[i]) ans[i]=ans[i+1]+(ll)(d[i+1]-d[i])*w[P[i]-1];
        else ans[i]=0;
    }
    return ans;
}
