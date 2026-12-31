// Standalone cross-check of a section of the D=27 computation.
// No precomputed residue classes, packed masks, batching or Montgomery reduction.
// Build: g++ -O3 -std=c++17 reference27.cpp -o reference27
// Run:   ./reference27 0 1907 3814
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <vector>

using namespace std;
using u64=uint64_t;
const int A=1000000000, W=8192, L=131072, P=8192;
vector<int> primes;
bool fermat(u64 n) {
    u64 x=2,r=1;
    for(u64 e=n-1; e; e/=2) {
        if(e%2) r=(__uint128_t(r)*x)%n;
        x=(__uint128_t(x)*x)%n;
    }
    return r==1;
}
void check(int part) {
    int lo=max(0,part*L-P), hi=(part+1)*L+P;
    // Only allocate the rows touched. Use one byte per position.
    vector<vector<unsigned char>> tested(W);
    vector<pair<int,int>> queue;
    int ntests=0;
    auto consider=[&](int a,int b) {
        if(a<A || b<0 || 2*b>a) return;
        if(a>=A+W || b<lo || b>=hi) abort();
        auto& row=tested[a-A];
        if(row.empty()) row.resize(hi-lo);
        if(row[b-lo]) return;
        row[b-lo]=1;
        u64 n=u64(a)*a-u64(a)*b+u64(b)*b;
        if(!b) {
            if(a%3!=2 || a%2==0) return;
            n=a;
        } else {
            for(int p:primes) if(n%p==0) return;
        }
        ++ntests;
        if(fermat(n)) queue.emplace_back(a,b);
    };
    for(int a=A;a<A+6;++a)
        for(int b=part*L;b<(part+1)*L;++b) consider(a,b);

    vector<pair<int,int>> jumps;
    for(int i=-10;i<=10;i++) for(int j=-10;j<=10;j++)
        if((i||j) && i*i-i*j+j*j<=27) jumps.emplace_back(i,j);
    if(jumps.size()!=96) abort();
    int last=-1;
    for(size_t k=0;k<queue.size();k++) {
        auto [a,b]=queue[k];
        last=max(last,a-A);
        if(a>=A+W-6 || (lo>0 && b<lo+6) || b>=hi-6) abort();
        for(auto [i,j]:jumps) consider(a+i,b+j);
    }
    printf("%d %d %zu %d\n",part,last,queue.size(),ntests);
    fflush(stdout);
}
int main(int argc,char** argv) {
    for(int p=2;p<=700;++p) {
        bool prime=true;
        for(int d=2;d<p;++d) if(p%d==0) prime=false;
        if(prime) primes.push_back(p);
    }
    for(int i=1;i<argc;i++) {
        int k=atoi(argv[i]);
        if(k<0 || k>3814) return 2;
        check(k);
    }
}
