#include<bits/stdc++.h>
#include"cut.h"
using namespace std;
const int MOD=998244353;
int n,X1[4005],Y1[4005],X2[4005],Y2[4005];
vector<int> invv,fact,ivfact;

vector<int> makeP(int s){
    vector<int> p(s);
    for(int t=0;t<s;t++){
        long long v=1LL*s*fact[s-1]%MOD*ivfact[t]%MOD*ivfact[s-1-t]%MOD;
        p[t]=t&1?(MOD-v)%MOD:(int)v;
    }
    return p;
}
vector<int> mul(const vector<int>&a,const vector<int>&b){
    vector<int> c(a.size()+b.size()-1,0);
    for(size_t i=0;i<a.size();i++)if(a[i])
        for(size_t j=0;j<b.size();j++)if(b[j])
            c[i+j]=(c[i+j]+1LL*a[i]*b[j])%MOD;
    return c;
}
vector<int> H(const vector<int>&g){
    int d=g.size()-1;
    vector<int> h(d+3,0);
    long long c1=0;
    for(int m=0;m<=d;m++){
        long long t=1LL*g[m]*invv[m+1]%MOD;
        c1=(c1+t)%MOD;
        h[m+2]=(h[m+2]-t*invv[m+2]%MOD+MOD)%MOD;
    }
    h[1]=(h[1]+c1)%MOD;
    return h;
}
int integ(const vector<int>&g){
    long long s=0;
    for(size_t i=0;i<g.size();i++)s=(s+1LL*g[i]*invv[i+1])%MOD;
    return (int)s;
}

pair<int,int> solve(int x0,int y0,int x1,int y1,const vector<int>&ids){
    if(ids.empty())return {0,1};
    vector<int> V,Hh;
    for(int id:ids){
        if(X1[id]==X2[id]&&Y1[id]==y0&&Y2[id]==y1&&x0<X1[id]&&X1[id]<x1)V.push_back(id);
        else if(Y1[id]==Y2[id]&&X1[id]==x0&&X2[id]==x1&&y0<Y1[id]&&Y1[id]<y1)Hh.push_back(id);
    }
    if(V.empty()==Hh.empty())return {-1,0};
    bool ori=!V.empty();
    auto &C=ori?V:Hh;
    sort(C.begin(),C.end(),[&](int i,int j){return ori?X1[i]<X1[j]:Y1[i]<Y1[j];});
    int k=C.size();
    vector<int> cuts(k);
    for(int i=0;i<k;i++)cuts[i]=ori?X1[C[i]]:Y1[C[i]];
    vector<char> used(n,0);
    for(int id:C)used[id]=1;
    vector<vector<int>> slab(k+1);
    for(int id:ids)if(!used[id]){
        int pos=upper_bound(cuts.begin(),cuts.end(),ori?X1[id]:Y1[id])-cuts.begin();
        slab[pos].push_back(id);
    }
    vector<int> sz(k+1),A(k+1);
    for(int i=0;i<=k;i++){
        int nx0=x0,ny0=y0,nx1=x1,ny1=y1;
        if(ori){if(i>0)nx0=cuts[i-1];if(i<k)nx1=cuts[i];}
        else{if(i>0)ny0=cuts[i-1];if(i<k)ny1=cuts[i];}
        auto r=solve(nx0,ny0,nx1,ny1,slab[i]);
        if(r.first<0)return {-1,0};
        sz[i]=r.first;A[i]=r.second;
    }
    long long prod=1;
    for(int i=0;i<=k;i++)prod=prod*A[i]%MOD;
    long long P=1;
    for(int j=0;j<=k;){
        if(sz[j]==0){j++;continue;}
        int a=j;
        while(j<=k&&sz[j]>0)j++;
        int b=j-1;
        vector<int> g=makeP(sz[a]);
        if(a>0)g.insert(g.begin(),0);
        for(int t=a+1;t<=b;t++){
            g=H(g);
            g=mul(g,makeP(sz[t]));
        }
        if(b<k)g.insert(g.begin(),0);
        P=P*integ(g)%MOD;
    }
    int total=k;
    for(int i=0;i<=k;i++)total+=sz[i];
    return {total,(int)(prod*P%MOD)};
}

int count_orders(int n_, int x0, int y0, int x1, int y1,
    vector<int> a, vector<int> b, vector<int> c, vector<int> d){
    n=n_;
    for(int i=0;i<n;i++){
        X1[i]=min(a[i],c[i]);X2[i]=max(a[i],c[i]);
        Y1[i]=min(b[i],d[i]);Y2[i]=max(b[i],d[i]);
    }
    int SZ=n+7;
    invv.assign(SZ,0);fact.assign(SZ,1);ivfact.assign(SZ,1);
    invv[1]=1;
    for(int i=2;i<SZ;i++)invv[i]=(long long)(MOD-MOD/i)*invv[MOD%i]%MOD;
    for(int i=1;i<SZ;i++)fact[i]=1LL*fact[i-1]*i%MOD;
    auto pw=[](long long x,long long e){long long r=1;while(e){if(e&1)r=r*x%MOD;x=x*x%MOD;e>>=1;}return (int)r;};
    ivfact[SZ-1]=pw(fact[SZ-1],MOD-2);
    for(int i=SZ-1;i>0;i--)ivfact[i-1]=1LL*ivfact[i]*i%MOD;
    vector<int> ids(n);
    iota(ids.begin(),ids.end(),0);
    auto r=solve(x0,y0,x1,y1,ids);
    return r.first<0?0:(int)(1LL*r.second*fact[n]%MOD);
}
