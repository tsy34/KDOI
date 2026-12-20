#include<bits/stdc++.h>
#include"tile.h"
using namespace std;
using ll=long long;
using i128=__int128_t;
long long min_perimeter(ll a,ll b,ll c){
    ll g=std::gcd(a,c);
    ll A=a/g,C=c/g;
    auto F=[&](ll q,ll K)->i128{return (i128)b*q+(i128)g*K;};
    i128 best=F(1,A);
    if(A==1)return (ll)(2*best);
    if(C>A-C)C=A-C;
    if(A==2){
        best=min(best,F(2,1));
        return (ll)(2*best);
    }
    ll K=A-C,L=C,M=1,N=1,q=2;
    best=min(best,F(q,K));
    while(q<A){
        if(K>2*L){
            ll R=(K-L-1)/L;
            best=min(best,F(q,K));
            q+=R*M;
            K-=R*L;
            N+=R*M;
            best=min(best,F(q,K));
        }else if(K==2*L){
            q+=M;
            K=L;
            best=min(best,F(q,K));
            break;
        }else{
            ll nK=L,nM=N+M,nL=K-L,nN=M;
            q+=M;
            K=nK;L=nL;M=nM;N=nN;
            best=min(best,F(q,K));
        }
    }
    return (ll)(2*best);
}
