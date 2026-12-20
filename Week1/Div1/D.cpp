#include<bits/stdc++.h>
#include"telegram.h"
using namespace std;
using ll=long long;
const ll NEG=-(1LL<<60);
static vector<int> build_sa(const vector<int>& s){
    int n=s.size();
    vector<int> sa(n),rnk(n),tmp(n),y(n);
    int m=4;
    vector<int> cnt(max(m,n)+1);
    for(int x:s)cnt[x+1]++;
    for(int i=1;i<=m;i++)cnt[i]+=cnt[i-1];
    for(int i=0;i<n;i++)sa[--cnt[s[i]+1]]=i;
    int cls=0;
    for(int i=0;i<n;i++){
        if(i==0||s[sa[i]]!=s[sa[i-1]])cls++;
        rnk[sa[i]]=cls-1;
    }
    for(int k=1;k<n&&cls<n;k<<=1){
        int p=0;
        for(int i=n-k;i<n;i++)y[p++]=i;
        for(int i=0;i<n;i++)if(sa[i]>=k)y[p++]=sa[i]-k;
        fill(cnt.begin(),cnt.begin()+cls,0);
        for(int i=0;i<n;i++)cnt[rnk[y[i]]]++;
        for(int i=1;i<cls;i++)cnt[i]+=cnt[i-1];
        for(int i=n-1;i>=0;i--)sa[--cnt[rnk[y[i]]]]=y[i];
        tmp[sa[0]]=0;
        int ncls=1;
        for(int i=1;i<n;i++){
            int a=sa[i-1],b=sa[i];
            if(rnk[a]!=rnk[b]||(a+k<n?rnk[a+k]:-1)!=(b+k<n?rnk[b+k]:-1))ncls++;
            tmp[b]=ncls-1;
        }
        rnk=tmp;cls=ncls;
    }
    return sa;
}
static vector<int> build_lcp(const vector<int>& s,const vector<int>& sa){
    int n=s.size();
    vector<int> rk(n),lcp(n,0);
    for(int i=0;i<n;i++)rk[sa[i]]=i;
    int h=0;
    for(int i=0;i<n;i++){
        int r=rk[i];
        if(r==0)continue;
        int j=sa[r-1];
        while(i+h<n&&j+h<n&&s[i+h]==s[j+h])h++;
        lcp[r]=h;
        if(h)h--;
    }
    return lcp;
}

struct Trie{
    vector<array<int,2>> ch;
    vector<int> dep;
    vector<char> leaf;
    Trie(){ch.push_back({-1,-1});dep.push_back(0);leaf.push_back(0);}
    int newnode(int d){ch.push_back({-1,-1});dep.push_back(d);leaf.push_back(0);return ch.size()-1;}
};
static void buildTrie(Trie& tr,const vector<string>& w,vector<vector<int>>& paths){
    paths.assign(w.size(),{});
    for(size_t i=0;i<w.size();i++){
        int v=0;paths[i].push_back(0);
        for(char c:w[i]){
            int b=c-'0';
            if(tr.ch[v][b]==-1){int u=tr.newnode(tr.dep[v]+1);tr.ch[v][b]=u;}
            v=tr.ch[v][b];paths[i].push_back(v);
        }
        tr.leaf[v]=1;
    }
}
struct SAM{
    vector<array<int,3>> nx;
    vector<int> link,len;
    int last;
    SAM(int reserveLen=0){
        nx.reserve(2*reserveLen+5);link.reserve(2*reserveLen+5);len.reserve(2*reserveLen+5);
        nx.push_back({-1,-1,-1});link.push_back(-1);len.push_back(0);last=0;
    }
    void extend(int c){
        int cur=nx.size();
        nx.push_back({-1,-1,-1});len.push_back(len[last]+1);link.push_back(0);
        int p=last;
        while(p!=-1&&nx[p][c]==-1){nx[p][c]=cur;p=link[p];}
        if(p==-1)link[cur]=0;
        else{
            int q=nx[p][c];
            if(len[p]+1==len[q])link[cur]=q;
            else{
                int cl=nx.size();
                nx.push_back(nx[q]);len.push_back(len[p]+1);link.push_back(link[q]);
                while(p!=-1&&nx[p][c]==q){nx[p][c]=cl;p=link[p];}
                link[q]=link[cur]=cl;
            }
        }
        last=cur;
    }
};
struct SAMinfo{
    vector<ll> best,chain;
    vector<int> order;
};
static SAMinfo finalizeSAM(SAM& sam,const vector<pair<int,ll>>& marks){
    int m=sam.nx.size();
    int maxlen=0;
    for(int i=0;i<m;i++)maxlen=max(maxlen,sam.len[i]);
    vector<int> cnt(maxlen+1,0),ord(m);
    for(int i=0;i<m;i++)cnt[sam.len[i]]++;
    for(int i=1;i<=maxlen;i++)cnt[i]+=cnt[i-1];
    for(int i=m-1;i>=0;i--)ord[--cnt[sam.len[i]]]=i;
    vector<ll> best(m,NEG);
    for(auto &pr:marks){
        int st=pr.first;ll val=pr.second;
        if(val>best[st])best[st]=val;
    }
    for(int i=m-1;i>0;i--){
        int v=ord[i];
        int p=sam.link[v];
        if(best[v]>best[p])best[p]=best[v];
    }
    vector<ll> chain(m,NEG);
    for(int i=1;i<m;i++){
        int v=ord[i];
        ll val=chain[sam.link[v]];
        if(best[v]>NEG/2)val=max(val,(ll)sam.len[v]+best[v]);
        chain[v]=val;
    }
    return {best,chain,ord};
}
long long min_length(int n, int m, vector<string> a, vector<string> b){
    Trie trA,trB;
    vector<vector<int>> pathA,pathB;
    buildTrie(trA,a,pathA);
    buildTrie(trB,b,pathB);
    vector<int> baseA(n),baseB(m);
    int SA=0,SB=0;
    for(int i=0;i<n;i++){baseA[i]=SA;SA+=a[i].size();}
    for(int j=0;j<m;j++){baseB[j]=SB;SB+=b[j].size();}
    int tA=trA.ch.size(),tB=trB.ch.size();
    int Tlen=SA+n+SB+m;
    vector<int> T;T.reserve(Tlen);
    vector<int> tposA(SA),tposB(SB);
    vector<int> posToA(Tlen,-1),posToB(Tlen,-1),markA(Tlen,-1),markB(Tlen,-1);
    for(int i=0;i<n;i++){
        int L=a[i].size();
        int start=T.size();
        for(int p=0;p<L;p++){
            int pos=T.size();
            T.push_back(a[i][p]-'0');
            int st=baseA[i]+p;
            tposA[st]=pos;posToA[pos]=st;
        }
        markA[start]=i;
        T.push_back(3);
    }
    for(int j=0;j<m;j++){
        int L=b[j].size();
        int start=T.size();
        for(int p=0;p<L;p++){
            int pos=T.size();
            T.push_back(b[j][p]-'0');
            posToB[pos]=baseB[j]+p;
        }
        markB[start]=j;
        T.push_back(2);
    }
    vector<int> sa=build_sa(T),lcp=build_lcp(T,sa);
    int N=T.size();
    vector<int> bestLA(SA,0),bestWA(SA,-1);
    vector<int> bestLB(SB,0),bestWB(SB,-1);
    {
        int lastW=-1,mn=0;
        for(int r=0;r<N;r++){
            int p=sa[r];
            if(markB[p]!=-1){
                lastW=markB[p];mn=INT_MAX;
            }else{
                if(r>0&&lastW!=-1)mn=min(mn,lcp[r]);
                if(lastW!=-1&&posToA[p]!=-1){
                    int st=posToA[p];
                    if(mn>bestLA[st]||bestWA[st]==-1){bestLA[st]=mn;if(mn>0||bestWA[st]==-1)bestWA[st]=lastW;}
                    else if(mn==bestLA[st]&&bestWA[st]==-1)bestWA[st]=lastW;
                }
            }
        }
        lastW=-1;mn=0;
        for(int r=N-1;r>=0;r--){
            int p=sa[r];
            if(markB[p]!=-1){
                lastW=markB[p];mn=INT_MAX;
            }else{
                if(r<N-1&&lastW!=-1)mn=min(mn,lcp[r+1]);
                if(lastW!=-1&&posToA[p]!=-1){
                    int st=posToA[p];
                    if(mn>bestLA[st]||bestWA[st]==-1){bestLA[st]=mn;if(mn>0||bestWA[st]==-1)bestWA[st]=lastW;}
                    else if(mn==bestLA[st]&&bestWA[st]==-1)bestWA[st]=lastW;
                }
            }
        }
    }
    {
        int lastW=-1,mn=0;
        for(int r=0;r<N;r++){
            int p=sa[r];
            if(markA[p]!=-1){
                lastW=markA[p];mn=INT_MAX;
            }else{
                if(r>0&&lastW!=-1)mn=min(mn,lcp[r]);
                if(lastW!=-1&&posToB[p]!=-1){
                    int st=posToB[p];
                    int val=mn;
                    if(val>bestLB[st]||bestWB[st]==-1){bestLB[st]=val;if(val>0||bestWB[st]==-1)bestWB[st]=lastW;}
                    else if(val==bestLB[st]&&bestWB[st]==-1)bestWB[st]=lastW;
                }
            }
        }
        lastW=-1;mn=0;
        for(int r=N-1;r>=0;r--){
            int p=sa[r];
            if(markA[p]!=-1){
                lastW=markA[p];mn=INT_MAX;
            }else{
                if(r<N-1&&lastW!=-1)mn=min(mn,lcp[r+1]);
                if(lastW!=-1&&posToB[p]!=-1){
                    int st=posToB[p];
                    int val=mn;
                    if(val>bestLB[st]||bestWB[st]==-1){bestLB[st]=val;if(val>0||bestWB[st]==-1)bestWB[st]=lastW;}
                    else if(val==bestLB[st]&&bestWB[st]==-1)bestWB[st]=lastW;
                }
            }
        }
    }
    int offB=SA;
    int offAuxA=SA+SB;
    int offAuxB=SA+SB+tA;
    int idE=SA+SB+tA+tB;
    int idEnd=idE+1;
    int nodes=idEnd+1;
    vector<int> head(nodes,-1),eto,enxt,ew,indeg(nodes,0);
    eto.reserve(4*(SA+SB)+n+5);enxt.reserve(4*(SA+SB)+n+5);ew.reserve(4*(SA+SB)+n+5);
    auto addEdge=[&](int u,int v,int w){
        eto.push_back(v);ew.push_back(w);enxt.push_back(head[u]);head[u]=eto.size()-1;indeg[v]++;
    };
    for(int i=0;i<n;i++)addEdge(idE,baseA[i],0);
    auto handleState=[&](int st,int idGlobal,int wordIdx,bool isA){
        int len = isA ? (int)a[wordIdx].size() : (int)b[wordIdx].size();
        int pos = st - (isA?baseA[wordIdx]:baseB[wordIdx]);
        int rem=len-pos;
        int L = isA?bestLA[st]:bestLB[st];
        int wid = isA?bestWA[st]:bestWB[st];
        if(L<rem){
            if(L>0&&wid>=0){
                int wlen = isA?(int)b[wid].size():(int)a[wid].size();
                if(L==wlen){
                    addEdge(idGlobal, (isA?baseA[wordIdx]:offB+baseB[wordIdx]) + pos + L, L);
                    return;
                }
            }
            addEdge(idGlobal,idEnd,L);
        }else{ // L==rem
            if(L>0&&wid>=0){
                int wlen = isA?(int)b[wid].size():(int)a[wid].size();
                if(L==wlen){
                    addEdge(idGlobal,idE,L);
                    return;
                }
                int node = isA ? pathB[wid][rem] : pathA[wid][rem];
                int aux = isA ? offAuxB+node : offAuxA+node;
                addEdge(idGlobal,aux,L);
                return;
            }
            addEdge(idGlobal,idEnd,0);
        }
    };
    for(int i=0;i<n;i++){
        int L=a[i].size();
        for(int p=0;p<L;p++){
            int st=baseA[i]+p;
            handleState(st,st,i,true);
        }
    }
    for(int j=0;j<m;j++){
        int L=b[j].size();
        for(int p=0;p<L;p++){
            int st=baseB[j]+p;
            handleState(st,offB+st,j,false);
        }
    }
    for(int i=0;i<n;i++){
        int L=a[i].size();
        for(int d=1;d<L;d++){
            int node=pathA[i][d];
            addEdge(offAuxA+node, baseA[i]+d, 0);
        }
    }
    for(int j=0;j<m;j++){
        int L=b[j].size();
        for(int d=1;d<L;d++){
            int node=pathB[j][d];
            addEdge(offAuxB+node, offB+baseB[j]+d, 0);
        }
    }
    vector<int> q;q.reserve(nodes);
    for(int i=0;i<nodes;i++)if(indeg[i]==0)q.push_back(i);
    size_t qh=0;
    vector<int> topo;topo.reserve(nodes);
    while(qh<q.size()){
        int u=q[qh++];topo.push_back(u);
        for(int e=head[u];e!=-1;e=enxt[e]){
            int v=eto[e];
            if(--indeg[v]==0)q.push_back(v);
        }
    }
    if((int)topo.size()!=nodes)return -1;
    vector<ll> dp(nodes,0);
    for(int idx=nodes-1;idx>=0;idx--){
        int u=topo[idx];
        ll bestVal=0;
        for(int e=head[u];e!=-1;e=enxt[e]){
            ll val=(ll)ew[e]+dp[eto[e]];
            if(val>bestVal)bestVal=val;
        }
        dp[u]=bestVal;
    }
    ll dpE=dp[idE];
    auto buildSAMwithValues=[&](const vector<string>& words,bool isA,
        const vector<int>& base,const vector<ll>& dp, ll dpE, SAMinfo& info)->SAM{
        SAM sam(SA+SB+words.size()+5);
        vector<pair<int,ll>> marks;
        int tot=0;for(auto &w:words)tot+=w.size()+1;
        marks.reserve(tot);
        for(size_t idx=0;idx<words.size();idx++){
            int L=words[idx].size();
            for(int p=0;p<L;p++){
                sam.extend(words[idx][p]-'0');
                int st=isA?(base[idx]+p):(offB+base[idx]+p);
                ll after;
                if(p+1==L)after=dpE;
                else{
                    int stAfter=isA?(base[idx]+p+1):(offB+base[idx]+p+1);
                    after=dp[stAfter];
                }
                marks.push_back({sam.last,after});
            }
            if(idx+1<words.size())sam.extend(2);
        }
        info=finalizeSAM(sam,marks);
        return sam;
    };
    SAMinfo infoA,infoB;
    SAM samA=buildSAMwithValues(a,true,baseA,dp,dpE,infoA);
    SAM samB=buildSAMwithValues(b,false,baseB,dp,dpE,infoB);

    ll LCSmax=0;
    ll suffixMax=0;
    auto scanWords=[&](const vector<string>& words,SAM& sam,const SAMinfo& info,bool needLCS){
        for(auto &w:words){
            int v=0,l=0;
            for(char ch:w){
                int c=ch-'0';
                while(v&&sam.nx[v][c]==-1){v=sam.link[v];l=sam.len[v];}
                if(sam.nx[v][c]!=-1){v=sam.nx[v][c];l++;}
                else{v=0;l=0;}
                if(needLCS&&l>LCSmax)LCSmax=l;
            }
            while(v&&sam.len[sam.link[v]]>=l)v=sam.link[v];
            if(l>0){
                if(info.best[v]>NEG/2){
                    ll cand=l+info.best[v];
                    if(cand>suffixMax)suffixMax=cand;
                }
                int p=sam.link[v];
                if(p>=0&&info.chain[p]>suffixMax)suffixMax=info.chain[p];
            }
        }
    };
    scanWords(a,samB,infoB,true);
    scanWords(b,samA,infoA,false);
    ll R=max(LCSmax,suffixMax);
    return R+1;
}
