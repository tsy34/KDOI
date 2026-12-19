#include<bits/stdc++.h>
#include"scoregap.h"
using namespace std;
int longest_streak(int n, vector<int> d){
    const int NEG=-1e9;
    vector<int>sv;
    vector<array<int,2>>dp;
    int best=0;
    if(n==0) return 0;
    if(d[0]==0){
        sv={0};
        dp.assign(1,{NEG,NEG});
    }else{
        sv={d[0],-d[0]};
        dp.assign(2,{NEG,NEG});
    }
    for(int k=0;k<(int)sv.size();k++){
        int step=sv[k]-0;
        if(step==1){
            dp[k][0]=1;
            best=max(best,1);
        }else if(step==-1){
            dp[k][1]=1;
            best=max(best,1);
        }
    }
    for(int i=1;i<n;i++){
        vector<int>nsv;
        if(d[i]==0)nsv={0};
        else nsv={d[i],-d[i]};
        vector<array<int,2>>ndp(nsv.size());
        for(auto&a:ndp)a={NEG,NEG};
        for(int p=0;p<(int)sv.size();p++){
            for(int t=0;t<(int)nsv.size();t++){
                int diff=nsv[t]-sv[p];
                if(diff!=1&&diff!=-1) continue;
                int st=(diff==1?0:1);
                for(int ls=0;ls<2;ls++){
                    if(dp[p][ls]==NEG) continue;
                    int nl=(ls==st?dp[p][ls]+1:1);
                    ndp[t][st]=max(ndp[t][st],nl);
                    best=max(best,nl);
                }
            }
        }
        sv.swap(nsv);
        dp.swap(ndp);
    }
    return best;
}
