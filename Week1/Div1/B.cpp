#include<bits/stdc++.h>
#include"water.h"
using namespace std;
using ll=long long;
using V=vector<ll>;

variant<bool,V> set_prices(int n,int k,vector<int> d,vector<int> u,vector<int> v,
    vector<int> w,vector<int> s,vector<int> c){
    int m=n-1;
    vector<vector<pair<int,int>>> g(n);
    for(int i=0;i<m;i++){g[u[i]].push_back({v[i],i});g[v[i]].push_back({u[i],i});}
    vector<int> sta(n,-1);for(int j=0;j<k;j++)sta[s[j]]=j;
    vector<int> par(n,-1),pe(n,-1),ord,st={s[0]};
    par[s[0]]=s[0];
    while(!st.empty()){
        int x=st.back();st.pop_back();ord.push_back(x);
        for(auto [y,id]:g[x])if(par[y]<0){par[y]=x;pe[y]=id;st.push_back(y);}
    }
    vector<ll> osum(n);vector<int> ost(n,-1);vector<char> cut(m);
    bool bad=0;
    for(int it=n-1;it>=0&&!bad;it--){
        int x=ord[it],sj=sta[x];ll sm=d[x];
        for(auto [y,id]:g[x])if(y!=par[x]&&osum[y]>0){
            if(ost[y]>=0){if(sj>=0){bad=1;break;}sj=ost[y];}
            sm+=osum[y];
        }
        if(bad)break;
        if(sj<0)osum[x]=sm,ost[x]=-1;
        else if(sm>c[sj])bad=1;
        else if(sm==c[sj]){osum[x]=0;ost[x]=-1;if(pe[x]>=0)cut[pe[x]]=1;}
        else osum[x]=sm,ost[x]=sj;
    }
    if(bad||osum[s[0]]!=0)return false;
    vector<int> comp(n,-1);vector<ll> dist(n),sumc(k);
    for(int j=0;j<k;j++){
        int r=s[j];if(comp[r]>=0)return false;
        comp[r]=j;vector<int> q={r};
        while(!q.empty()){
            int x=q.back();q.pop_back();
            for(auto [y,id]:g[x])if(!cut[id]&&comp[y]<0){comp[y]=j;dist[y]=dist[x]+w[id];q.push_back(y);}
        }
    }
    for(int x=0;x<n;x++){if(comp[x]<0)return false;sumc[comp[x]]+=d[x];}
    for(int j=0;j<k;j++)if(sumc[j]!=c[j])return false;
    struct CE{int to;ll L,R;};
    vector<vector<CE>> cg(k);
    for(int id=0;id<m;id++)if(cut[id]){
        int a=comp[u[id]],b=comp[v[id]];
        if(a==b)return false;
        ll A=dist[u[id]],B=dist[v[id]],ww=w[id];
        ll l=B-A-ww+1,r=B-A+ww-1;
        cg[a].push_back({b,l,r});cg[b].push_back({a,-r,-l});
    }
    vector<int> cp(k,-1),co{0};vector<ll> cL(k),cR(k);
    cp[0]=-2;
    for(size_t i=0;i<co.size();i++)for(auto e:cg[co[i]])if(cp[e.to]==-1){
        cp[e.to]=co[i];cL[e.to]=e.L;cR[e.to]=e.R;co.push_back(e.to);
    }
    if((int)co.size()!=k)return false;
    vector<ll> lo(k),hi(k);
    auto ok=[&](ll H){
        for(int ii=k-1;ii>=0;ii--){
            int x=co[ii];ll l=0,h=H;
            for(auto e:cg[x])if(cp[e.to]==x){
                l=max(l,lo[e.to]+cL[e.to]);h=min(h,hi[e.to]+cR[e.to]);
            }
            if(l>h)return false;
            lo[x]=l;hi[x]=h;
        }
        return true;
    };
    ll H=1;while(!ok(H))H*=2;
    ll L=0,R=H;
    while(L<R){ll M=(L+R)/2;if(ok(M))R=M;else L=M+1;}
    ok(L);
    V p(k);p[0]=lo[0];
    for(int x:co)for(auto e:cg[x])if(cp[e.to]==x)p[e.to]=max(lo[e.to],p[x]-cR[e.to]);
    ll mn=*min_element(p.begin(),p.end());
    for(ll &x:p)x-=mn;
    return p;
}
