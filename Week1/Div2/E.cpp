#include<bits/stdc++.h>
#include"stamps.h"
using namespace std;
using ll=long long;
const int mod=998244353, G=3;
int modpow(ll a,ll e){
    ll r=1;
    while(e){
        if(e&1)r=r*a%mod;
        a=a*a%mod;
        e>>=1;
    }
    return (int)r;
}
void ntt(vector<int>&a,bool invert){
    int n=a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(;j&bit;bit>>=1)j^=bit;
        j^=bit;
        if(i<j)swap(a[i],a[j]);
    }
    for(int len=2;len<=n;len<<=1){
        int wlen=modpow(G,(mod-1)/len);
        if(invert)wlen=modpow(wlen,mod-2);
        for(int i=0;i<n;i+=len){
            ll w=1;
            for(int j=0;j<len/2;j++){
                int u=a[i+j], v=(int)(w*a[i+j+len/2]%mod);
                a[i+j]=u+v<mod?u+v:u+v-mod;
                a[i+j+len/2]=u-v>=0?u-v:u-v+mod;
                w=w*wlen%mod;
            }
        }
    }
    if(invert){
        int invn=modpow(n,mod-2);
        for(int &x:a)x=(ll)x*invn%mod;
    }
}
vector<int> multiply(const vector<int>&a,const vector<int>&b){
    if(a.empty()||b.empty())return {};
    if(min(a.size(),b.size())<=32){
        vector<int> c(a.size()+b.size()-1,0);
        for(size_t i=0;i<a.size();i++)if(a[i])
            for(size_t j=0;j<b.size();j++)
                c[i+j]=(c[i+j]+(ll)a[i]*b[j])%mod;
        return c;
    }
    int need=a.size()+b.size()-1;
    int n=1;while(n<need)n<<=1;
    vector<int> fa(a.begin(),a.end()),fb(b.begin(),b.end());
    fa.resize(n);fb.resize(n);
    ntt(fa,false);ntt(fb,false);
    for(int i=0;i<n;i++)fa[i]=(ll)fa[i]*fb[i]%mod;
    ntt(fa,true);
    fa.resize(need);
    return fa;
}
vector<int> first_repeat(int n, vector<int> c){
    ll N=0;
    for(int x:c)N+=x;
    int NN=(int)N;
    vector<int> freq(NN+1,0);
    for(int x:c)freq[x]++;
    vector<int> fact(NN+2),invfact(NN+2);
    fact[0]=1;
    for(int i=1;i<=NN+1;i++)fact[i]=(ll)fact[i-1]*i%mod;
    invfact[NN+1]=modpow(fact[NN+1],mod-2);
    for(int i=NN+1;i>0;i--)invfact[i-1]=(ll)invfact[i]*i%mod;
    vector<vector<int>> polys;
    for(int v=1;v<=NN;v++){
        int m=freq[v];
        if(!m)continue;
        vector<int> poly(m+1);
        ll pw=1;
        for(int k=0;k<=m;k++){
            poly[k]=(ll)fact[m]*invfact[k]%mod*invfact[m-k]%mod*pw%mod;
            pw=pw*v%mod;
        }
        polys.push_back(move(poly));
    }
    typedef pair<int,int> pii;
    priority_queue<pii,vector<pii>,greater<pii>> pq;
    for(int i=0;i<(int)polys.size();i++)pq.push({(int)polys[i].size(),i});
    while(pq.size()>1){
        auto [s1,i1]=pq.top();pq.pop();
        auto [s2,i2]=pq.top();pq.pop();
        vector<int> prod=multiply(polys[i1],polys[i2]);
        polys[i1].clear();polys[i2].clear();
        polys.push_back(move(prod));
        pq.push({(int)polys.back().size(),(int)polys.size()-1});
    }
    vector<int> Q=polys[pq.top().second];
    Q.resize(n+1);
    vector<int> w(n);
    for(int m=0;m<n;m++){
        w[m]=(ll)fact[m+1]*fact[NN-m-2]%mod*invfact[NN]%mod;
    }
    vector<int> ans(n,0);
    vector<int> doneVal(NN+1,0);
    for(int i=0;i<n;i++){
        int v=c[i];
        if(v==1){ans[i]=0;continue;}
        if(doneVal[v]){continue;}
        vector<int> R(n);
        R[0]=Q[0];
        for(int m=1;m<n;m++){
            ll val=(ll)Q[m]-(ll)v*R[m-1]%mod;
            if(val<0)val+=mod;
            R[m]=(int)val;
        }
        ll L=0;
        for(int m=0;m<n;m++)L=(L+(ll)w[m]*R[m])%mod;
        doneVal[v]=1;
        ll pv=(ll)v*(v-1)%mod*L%mod;
        for(int j=0;j<n;j++)if(c[j]==v)ans[j]=(int)pv;
    }
    return ans;
}
