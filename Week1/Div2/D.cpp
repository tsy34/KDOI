#include<bits/stdc++.h>
#include"rehearsal.h"
using namespace std;
struct DSU{
    vector<int>p,sz;
    DSU(int n):p(n),sz(n,1){iota(p.begin(),p.end(),0);}
    int find(int x){
        while(p[x]!=x){
            p[x]=p[p[x]];
            x=p[x];
        }
        return x;
    }
    bool unite(int a,int b){
        a=find(a);b=find(b);
        if(a==b)return 0;
        if(sz[a]<sz[b])swap(a,b);
        p[b]=a;sz[a]+=sz[b];
        return 1;
    }
};
variant<bool,Plan>restore(int n,vector<int> d,vector<vector<int>>a){
    vector<int>ptr(n,0);
    vector<int>cur(n);
    iota(cur.begin(),cur.end(),0);
    vector<pair<int,int>>swaps;
    vector<pair<int,int>>edges;
    long long S=0;
    for(int i=0;i<n;i++) S+=d[i];
    swaps.reserve(S/2);
    edges.reserve(S/2);
    vector<pair<int,int>>que;
    que.reserve(2*(size_t)S+10);
    size_t qh=0;
    auto expect=[&](int i)->int{
        if(ptr[i]>=d[i])return -1;
        return a[i][ptr[i]];
    };
    for(int i=0;i<n;i++){
        if(ptr[i]>=d[i])continue;
        int j=a[i][ptr[i]];
        if(j<0||j>=n||j==i)continue;
        if(ptr[j]<d[j]&&a[j][ptr[j]]==i){
            if(i<j)que.push_back({i,j});
        }
    }
    while(qh<que.size()){
        auto [u,v]=que[qh++];
        if(u==v)continue;
        if(ptr[u]>=d[u]||ptr[v]>=d[v])continue;
        if(a[u][ptr[u]]!=v||a[v][ptr[v]]!=u)continue;
        swaps.push_back({u,v});
        int cu=cur[u],cv=cur[v];
        edges.push_back({min(cu,cv),max(cu,cv)});
        swap(cur[u],cur[v]);
        ptr[u]++;ptr[v]++;
        if(ptr[u]<d[u]){
            int w=a[u][ptr[u]];
            if(w>=0&&w<n&&w!=u&&ptr[w]<d[w]&&a[w][ptr[w]]==u)
                que.push_back({u,w});
        }
        if(ptr[v]<d[v]){
            int w=a[v][ptr[v]];
            if(w>=0&&w<n&&w!=v&&ptr[w]<d[w]&&a[w][ptr[w]]==v)
                que.push_back({v,w});
        }
    }
    for(int i=0;i<n;i++)if(ptr[i]!=d[i])return false;
    sort(edges.begin(),edges.end());
    edges.erase(unique(edges.begin(),edges.end()),edges.end());
    vector<int> deg(n,0);
    for(auto &e:edges){
        int u=e.first,v=e.second;
        if(u==v)return false;
        deg[u]++;deg[v]++;
        if(deg[u]>2||deg[v]>2)return false;
    }
    DSU dsu(n);
    for(auto &e:edges){
        if(!dsu.unite(e.first,e.second))return false;
    }
    vector<vector<int>>g(n);
    for(auto &e:edges){g[e.first].push_back(e.second);g[e.second].push_back(e.first);}
    vector<int> order;
    order.reserve(n);
    vector<char> vis(n,0);
    for(int i=0;i<n;i++){
        if(!vis[i]&&deg[i]<=1){
            int prev=-1,curv=i;
            while(curv!=-1&&!vis[curv]){
                vis[curv]=1;order.push_back(curv);
                int nxt=-1;
                for(int w:g[curv])if(w!=prev&&!vis[w]){nxt=w;break;}
                prev=curv;curv=nxt;
            }
        }
    }
    Plan plan;
    plan.order=order;
    plan.swaps=swaps;
    return plan;
}
