// Standalone cross-check of a section of the D=28 computation.
// No precomputed residue classes, packed masks, batching or Montgomery reduction.
// Build: g++ -O3 -std=c++17 reference28.cpp -o reference28
// Run:   ./reference28 0 30517 61035
// Run:   ./reference28 --radius   (section 0 with a radial maximizer)
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>
#include <vector>

using namespace std;
using I=int64_t;
using U=__uint128_t;
const I A=8000000000LL, W=12288, L=65536, P=12288;
vector<int> primes;
// All moduli have at most 66 bits. Split the multiplicand at 33 bits
// so that no intermediate product or sum exceeds 100 bits.
bool fermat(U n) {
    U r=1;
    for(int i=65;i>=0;--i) {
        U hi=r*(r>>33)%n;
        r=((hi<<33)+r*(r% (U(1)<<33)))%n;
        if(((n-1)>>i)&1) r=2*r%n;
    }
    return r==1;
}
void check(int part, bool radius=false) {
    I lo=max(I(0),part*L-P), hi=(part+1)*L+P;
    // Only allocate the rows touched. Use one byte per position.
    vector<vector<unsigned char>> tested(W);
    vector<pair<I,I>> queue;
    int ntests=0;
    auto consider=[&](I a,I b) {
        if(a<A || b<0 || 2*b>a) return;
        if(a>=A+W || b<lo || b>=hi) abort();
        auto& row=tested[a-A];
        if(row.empty()) row.resize(hi-lo);
        if(row[b-lo]) return;
        row[b-lo]=1;
        U n=U(a)*a-U(a)*b+U(b)*b;
        if(!b) {
            if(a%3!=2 || a%2==0) return;
            n=a;
        } else {
            for(int p:primes) if(n%p==0) return;
        }
        ++ntests;
        if(fermat(n)) queue.emplace_back(a,b);
    };
    for(I a=A;a<A+6;++a)
        for(I b=part*L;b<(part+1)*L;++b) consider(a,b);

    vector<pair<int,int>> jumps;
    for(int i=-10;i<=10;i++) for(int j=-10;j<=10;j++)
        if((i||j) && i*i-i*j+j*j<=28) jumps.emplace_back(i,j);
    if(jumps.size()!=108) abort();
    int last=-1;
    for(size_t k=0;k<queue.size();k++) {
        auto [a,b]=queue[k];
        last=max(last,int(a-A));
        if(a>=A+W-6 || (lo>0 && b<lo+6) || b>=hi-6) abort();
        for(auto [i,j]:jumps) consider(a+i,b+j);
    }
    printf("%d %d %zu %d",part,last,queue.size(),ntests);
    if(radius) {
        // Maximize squared distance over ALL reached candidates, including
        // axis points where the primality test used a instead of a^2.
        U best=0;
        I x=0,y=0;
        for(auto [a,b]:queue) {
            U d=U(a)*a-U(b)*(a-b);
            if(d>best) {best=d; x=a; y=b;}
        }
        printf(" %ld %ld",long(x),long(y));
    }
    putchar('\n');
    fflush(stdout);
}
int main(int argc,char** argv) {
    for(int p=2;p<=700;++p) {
        bool prime=true;
        for(int d=2;d<p;++d) if(p%d==0) prime=false;
        if(prime) primes.push_back(p);
    }
    if(argc==2 && std::strcmp(argv[1],"--radius")==0) {
        check(0,true);
        return 0;
    }
    for(int i=1;i<argc;i++) {
        int k=atoi(argv[i]);
        if(k<0 || k>61035) return 2;
        check(k);
    }
}
