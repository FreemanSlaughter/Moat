// g++ -O3 -march=native -fopenmp sparse.cpp -o moat
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <unordered_map>
#include <array>
#include <omp.h>
using namespace std;
using u64 = uint64_t;
using i64 = int64_t;
struct Root {int p, d;};
vector<Root> roots;
vector<int> inert;
int power(int a, int k, int p) {
    i64 t = 1, b = a;
    for (; k; k >>= 1, b = b*b%p)
        if (k&1) t = t*b%p;
    return int(t);
}
// For split p, c is a nontrivial cube root of 1. Then -c and 1+c
// solve d^2-d+1 = 0. A root d deletes all b = d*a (mod p).
void init(int bound) {
    vector<bool> composite(bound+1);
    roots.push_back({3,2});
    for (int p=2; p<=bound; ++p) if (!composite[p]) {
        if (i64(p)*p<=bound)
            for (int j=p*p; j<=bound; j+=p) composite[j]=true;
        if (p%3==2) inert.push_back(p);
        if (p%3==1) {
            int c=1;
            for (int t=2; c==1; ++t) c=power(t,(p-1)/3,p);
            for (int d : {p-c,c+1}) {
                assert((i64(d)*d-d+1)%p==0);
                roots.push_back({p,d});
            }
        }
    }
}
void clearbit(u64 *s,int b) { s[b>>6] &= ~(u64(1)<<(b&63)); }
// Bits in s represent 0 <= b <= a/2. Delete multiples of inert p,
// then sieve the root progressions, in cache-sized blocks for small p.
// Handle the real axis separately because inert primes have square norm.
void sieve(u64 *s, int a) {
    int B=a/2;
    fill_n(s,B/64,~u64(0));
    s[B/64]=~u64(0)>>(63-B%64);
    for (int p : inert) {
        if(p>a) break;
        if (a%p==0)
            for(int b=0;b<=B;b+=p) clearbit(s,b);
    }
    constexpr int block=1<<18;
    size_t r=0;
    while(r<roots.size() && roots[r].p<65536) ++r;
    vector<int> pos(r);
    for(size_t k=0;k<r;k++) pos[k]=i64(a)*roots[k].d%roots[k].p;
    for(int lo=0;lo<=B;lo+=block) {
        int hi=min(B,lo+block-1);
        for(size_t k=0;k<r;k++) {
            int j=pos[k],p=roots[k].p;
            for(;j<=hi;j+=p) clearbit(s,j);
            pos[k]=j;
        }
    }
    for(size_t k=r;k<roots.size();k++) {
        auto [p,d]=roots[k];
        for(int j=i64(a)*d%p;j<=B;j+=p) clearbit(s,j);
    }
    clearbit(s,0);
    if(a%3==2) {
        for(int p=2;p*p<=a;p++) if(a%p==0) return;
        s[0]|=1;
    }
}
// One-sided primality filter used only in the outer part of the strip.
// For b>0 a genuine prime has prime norm, so passes by Fermat.
bool candidate(i64 a,i64 b) {
    if(b<0 || b>a/2) return false;
    if(b==0) {
        if(a%3!=2) return false;
        for(i64 p=2;p*p<=a;p++) if(a%p==0) return false;
        return true;
    }
    u64 n=a*a-a*b+b*b;
    if(n%2==0||n%3==0||n%7==0||n%13==0||n%19==0||n%31==0||n%37==0||
        n%43==0||n%61==0||n%67==0||n%73==0||n%79==0||n%97==0) return false;
    u64 r=1;
    for(int k=63-__builtin_clzll(n-1);k>=0;--k) {
        r=(__uint128_t(r)*r)%n;
        if(((n-1)>>k)&1) {r+=r;if(r>=n)r-=n;}
    }
    return r==1;
}
int main(int argc,char**argv) {
    assert(argc==5);
    int T=atoi(argv[4]);
    int A=atoi(argv[1]),W=atoi(argv[2]),D=atoi(argv[3]);
    assert(A>=100 && W>=20 && D>=1 && D<=30 && A<=1000000000-W && i64(A)*A/2>A+W);
    assert(T>=16 && T<=W);
    double t=omp_get_wtime();
    init(A+W);
    printf("%zu roots in %.2fs\n",roots.size(),omp_get_wtime()-t);fflush(stdout);
    int h=0;
    while(3*(h+1)*(h+1)<=4*D) h++;
    // Keep one zero word at each end of a row and h zero rows below A.
    // Generate 16 rows at a time, only as far as the search requires.
    const i64 pitch=(A+W)/128+4;
    vector<vector<u64>> bits(W+2*h);
    for(int i=0;i<h;i++) bits[i].resize(pitch);
    int done=0;
    auto generate=[&](){
        int end=min(T,done+16);
        #pragma omp parallel for schedule(dynamic)
        for(int i=done;i<end;i++) {
            bits[i+h].resize(pitch);
            sieve(bits[i+h].data()+1,A+i);
        }
        done=end;
        if(done%64==0) {printf("row %d in %.2fs\n",done,omp_get_wtime()-t);fflush(stdout);}
    };
    generate();
    // For fixed change di in a, the allowed changes in b form an interval.
    struct Step {int di,left,sz;};
    vector<Step> steps;
    for(int i=-h;i<=h;i++) {
        int l=h+1,r=-h-1;
        for(int j=-h;j<=h;j++) if(i*i-i*j+j*j<=D) {
            l=min(l,j);r=max(r,j);
        }
        if(l<=r) steps.push_back({i,l,r-l+1});
    }
    struct Point {int i,b;};
    vector<Point> stack;
    i64 count=0;
    int last=-1;
    // Each entry holds the positions already tested in a block of 256.
    unordered_map<u64,array<u64,4>> tested;
    i64 outer=0;
    int arg=-1;
    // Search from every candidate in the first h rows. Each dense bit is
    // cleared when discovered, each sparse position tested at most once.
    for(int start=0;start<= (A+h)/2;start++) for(int row=0;row<h;row++) {
        u64 *s=bits[row+h].data()+1;
        if(!(s[start/64]>>(start%64)&1)) continue;
        clearbit(s,start);
        stack.push_back({row,start});
        while(!stack.empty()) {
            auto [i,b]=stack.back();stack.pop_back();
            count++;
            if(i>=T) ++outer;
            if(i>last) {
                last=i;arg=b;
                if(i>=T && i%100==0) {
                    printf("sparse row %d at b=%d, outer=%ld, blocks=%zu\n",i,b,long(outer),tested.size());fflush(stdout);
                }
            }
            if(i>=W-h) {
                printf("Inconclusive at row %d, b=%d\n",i,b);return 1;
            }
            if(i+h>=done && done<T) generate();
            for(auto [di,l,n]:steps) {
                if(i+di>=T) {
                    for(int j=max(0,b+l);j<b+l+n;j++) {
                        u64 key=(u64(i+di)<<32) + (j/256);
                        u64 &word=tested[key][j%256/64];
                        u64 bit=u64(1)<<(j%64);
                        if(word&bit) continue;
                        word|=bit;
                        if(candidate(A+i+di,j)) stack.push_back({i+di,j});
                    }
                    continue;
                }
                // Extract and erase the entire neighbor interval. The +64
                // accounts for the leading zero word. At most two words
                // are involved, even when the interval straddles a boundary.
                int x=b+l+64;
                u64 *q=bits[i+di+h].data()+x/64;
                int shift=x%64;
                u64 mask=(u64(1)<<n)-1;
                u64 hit=(*q>>shift)&mask;
                if(shift+n>64) hit|=(q[1]<<(64-shift))&mask;
                if(!hit) continue;
                *q &= ~(mask<<shift);
                if(shift+n>64) q[1]&=~(mask>>(64-shift));
                for(;hit;hit&=hit-1)
                    stack.push_back({i+di,b+l+__builtin_ctzll(hit)});
            }
        }
    }
    printf("T=%d outer=%ld arg=%d\n",T,long(outer),arg);
    printf("PASS A=%d W=%d D=%d h=%d visited=%ld last=%d elapsed=%.2f\n",
        A,W,D,h,long(count),last,omp_get_wtime()-t);
}
