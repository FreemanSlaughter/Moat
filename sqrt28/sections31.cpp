// Search for an Eisenstein moat with all jumps i^2-ij+j^2 <= 31 allowed.
// g++ -O3 -march=native -std=c++17 -fopenmp sections31.cpp -o sections31
#include "wide.h"
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <omp.h>
#include <algorithm>
#include <array>
using namespace std;
using u64=uint64_t;
using i64=int64_t;
constexpr int H=6;  // 3*i^2 <= 4*31
constexpr int B=16;
constexpr int K=1024;   // b coordinates per sieve block
constexpr int NW=K/64;
constexpr int SP=127;
constexpr int LIMIT=700;
struct Step {int di, left, width;};
vector<Step> steps;
struct Root {int p,d;};
vector<Root> small,large;
vector<int> inert;
struct alignas(64) Mask {u64 bit[NW];};
Mask masks[SP+1][SP];  // [p][r] clears all indices = r mod p
void init() {
    for(int i=-H;i<=H;++i) {
        int lo=H+1,hi=-H-1;
        for(int j=-H;j<=H;++j) if(i*i-i*j+j*j<=31) {
            lo=min(lo,j);hi=max(hi,j);
        }
        if(lo<=hi) steps.push_back({i,lo,hi-lo+1});
    }
    for(int p=2;p<=LIMIT;p++) {
        bool prime=true;
        for(int k=2;k*k<=p;k++) if(p%k==0) prime=false;
        if(!prime) continue;
        if(p%3==2) inert.push_back(p);
        for(int d=0;d<p;d++) if((d*d-d+1)%p==0)
            (p<=SP?small:large).push_back({p,d});
        if(p<=SP) for(int r=0;r<p;r++) {
            auto &m=masks[p][r].bit;
            fill_n(m,NW,~u64(0));
            for(int j=r;j<K;j+=p) m[j/64]&=~(u64(1)<<(j%64));
        }
    }
}
struct Point {int i,b;}; // i=a-A, b is relative to base
struct Result {
    i64 reached=0,tests=0,blocks=0;
    int last=-1,arg=-1;
    bool pass=false;
};
struct Section {
    i64 A,base;
    int W,L,U,low,high,cols;
    vector<Mask> &sieve;
    vector<unsigned char> ready;
    vector<Point> todo;
    Point wait[B];
    __uint128_t norm[B];
    int nw=0;
    Result result;
    // [L,U) is responsible for those seeds. [low,high) includes extra
    // space at both ends. A search reaching a side guard is inconclusive.
    Section(i64 A,int W,i64 origin,int length,int pad,vector<Mask> &storage):
        A(A),base(max(i64(0),origin-pad)),W(W),L(origin-base),U(L+length),low(0),high(U+pad),
        cols((high-low)/K),sieve(storage),ready(size_t(cols)*W) {
        sieve.resize(size_t(cols)*W);
        assert(low%K==0 && high%K==0 && low<=L && high>=U);
    }
    // Mark one interval [base,base+K) on row a. A cleared bit for
    // positive b proves that some p<=LIMIT divides a^2-a*b+b^2.
    void generate(Mask &m,i64 a,i64 base) {
        result.blocks++;
        fill_n(m.bit,NW,~u64(0));
        for(auto [p,d]:small) {
            int r=(i64(a)*d-base)%p;
            if(r<0) r+=p;
            const auto &other=masks[p][r];
            for(int k=0;k<NW;k++) m.bit[k]&=other.bit[k];
        }
        for(auto [p,d]:large) {
            int r=(i64(a)*d-base)%p;
            if(r<0) r+=p;
            for(int j=r;j<K;j+=p) m.bit[j/64]&=~(u64(1)<<(j%64));
        }
        for(int p:inert) if(a%p==0) {
            int r=(p-base%p)%p;
            for(int j=r;j<K;j+=p) m.bit[j/64]&=~(u64(1)<<(j%64));
        }
        // Keep all possible rational inert primes (b=0). Test a, not a^2.
        if(!base) {
            m.bit[0]&=~u64(1);
            if(a%3==2 && a%2) m.bit[0]|=1;
        }
        i64 end=max(i64(0),a/2-base+1);
        if(end<K) {
            m.bit[end/64]&=(u64(1)<<(end%64))-1;
            fill(m.bit+end/64+1,m.bit+NW,u64(0));
        }
    }
    inline u64& word(int i,int x) {
        size_t pos=size_t(i)*cols+(x-low)/K;
        if(!ready[pos]) {
            ready[pos]=1;
            generate(sieve[pos],A+i,base+x/K*K);
        }
        return sieve[pos].bit[(x/64)%NW];
    }
    void flush() {
        result.tests+=nw;
        for(int j=nw;j<B;j++) norm[j]=3;
        unsigned m=pass2(norm)&((1u<<nw)-1);
        for(;m;m&=m-1) todo.push_back(wait[__builtin_ctz(m)]);
        nw=0;
    }
    inline void offer(int i,int x,u64 mask) {
        u64 &s=word(i,x);
        u64 hit=s&mask;
        s&=~mask;
        for(;hit;hit&=hit-1) {
            int b=x+__builtin_ctzll(hit);
            i64 a=A+i;
            wait[nw]={i,b};
            i64 d=base+b;
            norm[nw++]=d?__uint128_t(a)*a-__uint128_t(d)*(a-d):a;
            if(nw==B) flush();
        }
    }
    Result run() {
        for(int seed=L;seed<U;seed+=K) {
            for(int i=0;i<H;i++)
                for(int b=seed;b<seed+K;b+=64) offer(i,b,~u64(0));
            while(nw || !todo.empty()) {
                if(todo.empty()) flush();
                if(todo.empty()) break;
                auto [i,b]=todo.back();
                todo.pop_back();
                result.reached++;
                if(i>result.last) {
                    result.last=i;
                    result.arg=b;
                }
                if(i>=W-H || (base>0 && b<low+H) || b>=high-H) return result;
                for(auto [di,left,n]:steps) {
                    int y=i+di;
                    if(y<0) continue;
                    int l=b+left;
                    int r=l+n-1;
                    if(r<0) continue;
                    l=max(l,0);
                    int x=l&~63;
                    u64 mask=(u64(1)<<(r-l+1))-1;
                    offer(y,x,mask<<(l-x));
                    if(r>=x+64) offer(y,x+64,mask>>(x+64-l));
                }
            }
        }
        result.pass=true;
        return result;
    }
};
int main(int argc,char **argv) {
    if(argc!=7) {
        fprintf(stderr,"usage: sections A W section_length padding first_section end_exclusive (0 for all remaining)\n");
        return 2;
    }
    i64 A=atoll(argv[1]); int W=atoi(argv[2]), len=atoi(argv[3]), pad=atoi(argv[4]);
    int first=atoi(argv[5]), end=atoi(argv[6]);
    assert(A>=1000 && A<=1000000000000LL && W>=20 && W<=1000000);
    assert(len>=K && len<=10000000 && len%K==0);
    assert(pad>=K && pad<=1000000 && pad%K==0);
    const int total=(A+H-1)/2/len+1;
    if(!end) end=total;
    assert(0<=first && first<end && end<=total);
    printf("A=%ld W=%d D=31 len=%d pad=%d sections=[%d,%d) total=%d\n",A,W,len,pad,first,end,total);
    fflush(stdout);
    init();
    double start=omp_get_wtime();
    vector<Result> results(end-first);
    #pragma omp parallel for schedule(dynamic) ordered
    for(int k=first;k<end;k++) {
        static thread_local vector<Mask> storage;
        Result r=Section(A,W,i64(k)*len,len,pad,storage).run();
        results[k-first]=r;
        #pragma omp ordered
        {
            printf("%d %s %d %d %ld %ld %ld %.3f\n",k,r.pass?"ok":"inconclusive",
                r.last,r.arg,long(r.reached),long(r.tests),long(r.blocks),omp_get_wtime()-start);
            fflush(stdout);
        }
    }
    i64 n=0,tests=0,blocks=0;
    int last=-1,arg=-1,bad=0;
    for(auto r:results) {
        if(!r.pass) bad++;
        n+=r.reached;tests+=r.tests;blocks+=r.blocks;
        if(r.last>last) {last=r.last;arg=r.arg;}
    }
    if(bad){printf("INCONCLUSIVE %d\n",bad);return 1;}
    printf("%s [%d,%d) visits=%ld tests=%ld blocks=%ld last=%d arg=%d elapsed=%.2f\n",
        first==0 && end==total?"PASS":"PARTIAL",first,end,long(n),long(tests),long(blocks),last,arg,omp_get_wtime()-start);
}
