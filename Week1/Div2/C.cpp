#include<bits/stdc++.h>
#include"polygon.h"
using namespace std;
int min_bicolored_triangles(int n, string s){
    bool same=1;
    for(int i=1;i<n;i++){
        if(s[i]!=s[0]){
            same=0;
            break;
        }
    }
    if(same) return 0;
    int trans=0;
    for(int i=0;i<n;i++){
        if(s[i]!=s[(i+1)%n]){
            trans++;
        }
    }
    int p=-1;
    for(int i=0;i<n;i++){
        if(s[i]!=s[(i-1+n)%n]){
            p=i;
            break;
        }
    }
    vector<int>runs;
    int i=0;
    while(i<n){
        char col=s[(p+i)%n];
        int len=0;
        while(i<n&&s[(p+i)%n]==col){
            len++;
            i++;
        }
        runs.push_back(len==1?1:2);
    }
    int R=(int)runs.size();
    int N=R+R/2+10;
    vector<int>val(N),prv(N),nxt(N);
    vector<char>alive(N,0);
    for(int k=0;k<R;k++){
        val[k]=runs[k];
        alive[k]=1;
        prv[k]=(k-1+R)%R;
        nxt[k]=(k+1)%R;
    }
    int curId=R;
    int curV=0,curCnt=R;
    for(int k=0;k<R;k++) curV+=val[k];
    vector<int>cand;
    vector<int>ones;
    for(int k=0;k<R;k++){
        if(val[k]==1){
            ones.push_back(k);
            if(val[prv[k]]==2||val[nxt[k]]==2) cand.push_back(k);
        }
    }
    size_t ch=0;
    while(curV>3){
        int idx=-1;
        while(ch<cand.size()){
            int x=cand[ch++];
            if(alive[x]&&val[x]==1){
                if(val[prv[x]]==2||val[nxt[x]]==2){
                    idx=x;
                    break;
                }
            }
        }
        if(idx==-1){
            while(!ones.empty()){
                int x=ones.back();ones.pop_back();
                if(alive[x]&&val[x]==1){
                    idx=x;
                    break;
                }
            }
            if(idx==-1) break;
        }
        int p1=prv[idx],q=nxt[idx];
        int l=prv[p1],r=nxt[q];
        int vp=val[p1],vq=val[q];
        alive[p1]=alive[idx]=alive[q]=0;
        int z=curId++;
        val[z]=2;
        alive[z]=1;
        prv[z]=l;
        nxt[z]=r;
        nxt[l]=z;
        prv[r]=z;
        curV-=(vp+vq-1);
        curCnt-=2;
        if(val[l]==1) cand.push_back(l);
        if(val[r]==1) cand.push_back(r);
    }
    int g;
    if(curV<=3) g=0;
    else g=curCnt/2;
    return trans/2+g;
}
