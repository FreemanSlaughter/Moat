// Verify a finite barrier in the Eisenstein prime graph, allowing ALL
// jumps of squared Euclidean length at most 19. Build with
// g++ -O3 -std=c++17 eisen19.cpp -o eisen19 && ./eisen19
//
// Coordinates are a + b exp(i*pi/3). Fold into 0 <= b <= a. The region
// A <= a < A+W is the test strip. Every crossing contains a connected
// chain within the strip from its first 5 to its last 5 columns.
// Uses a sieve with no probabilistic tests. Only the inclusion of every
// prime in the candidate set is necessary to certify that no chain exists.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using i64 = int64_t;
using u64 = uint64_t;
static constexpr int A=3000000, W=2048, D=19, H=5;
static_assert(3*(H+1)*(H+1)>4*D); // all coordinate changes <= H
static_assert(i64(A)*A>2*(A+W));
struct Factor { int p, r; };
vector<Factor> roots;
vector<int> inert;
vector<u64> col[W];  // bit b in col[x] records an unvisited candidate at (A+x,b)
int made=0;

int power(i64 a,int n,int p){
    i64 t=1;
    while(n){
        if(n%2)t=t*a%p;
        n/=2; a=a*a%p;
    }
    return int(t);
}
void prepare(){
    constexpr int L=2*(A+W); // > sqrt(a^2+ab+b^2)
    vector<bool> composite(L+1);
    for(int p=2;p<=L;p++){
        if(composite[p]) continue;
        if(i64(p)*p<=L)
            for(int j=p*p;j<=L;j+=p) composite[j]=true;
        if(p==3){
            roots.push_back({3,1});
        }else if(p%3==2){
            inert.push_back(p);
        }else{
            // The two nontrivial cube roots mod p solve t^2+t+1=0.
            int r=1;
            for(int g=2;r==1;g++)r=power(g,(p-1)/3,p);
            if((i64(r)*r+r+1)%p!=0)abort();
            roots.push_back({p,r});
            roots.push_back({p,p-1-r});
        }
    }
}
bool axis_prime(int a){
    if(a%3!=2)return false;
    for(int p=2;p*p<=a;p++)if(a%p==0)return false;
    return true;
}
void generate(int x){
    const int a=A+x;
    auto &c=col[x];
    c.assign(a/64+2,~u64(0));
    // Never keep b>a. The last word is an extra zero for neighbor queries.
    c.back()=0; c[a/64] &= ~u64(0)>>(63-a%64);
    // If p|N(a,b), then b=r*a (mod p) for a root r, or p divides
    // both a and b when p is inert. Off axis such a point cannot be
    // prime since N exceeds every prime considered by this sieve.
    for(auto [p,r]:roots){
        for(int b=int(i64(a)*r%p);b<=a;b+=p)
            c[b/64]&=~(u64(1)<<(b%64));
    }
    for(int p:inert)if(a%p==0){
        for(int b=0;b<=a;b+=p)c[b/64]&=~(u64(1)<<(b%64));
    }
    // Rational inert primes on the real axis have composite norm.
    c[0]=(c[0]&~u64(1)) | u64(axis_prime(a));
    ++made;
}
struct Point {int x,b;};
int main(){
    prepare();
    int lo[2*H+1],hi[2*H+1];
    for(int i=-H;i<=H;i++){
        lo[i+H]=H+1; hi[i+H]=-H-1;
        for(int j=-H;j<=H;j++)if(i*i+i*j+j*j<=D){
            lo[i+H]=min(lo[i+H],j); hi[i+H]=max(hi[i+H],j);
        }
    }
    vector<Point> todo;
    i64 visited=0; int far=-1,far_b=-1;
    // Remove all candidates in [l,r] from one column and queue them.
    auto take=[&](int x,int l,int r){
        if(x<0 || x>=W) return;
        if(col[x].empty())generate(x);
        int a=A+x;
        l=max(l,0); r=min(r,a);
        if(l>r)return;
        auto &c=col[x];
        for(int w=l/64;w<=r/64;w++){
            u64 mask=~u64(0);
            if(w==l/64)mask&=~u64(0)<<(l%64);
            if(w==r/64)mask&=~u64(0)>>(63-r%64);
            u64 bits=c[w]&mask;
            c[w]&=~bits;
            for(;bits;bits&=bits-1)todo.push_back({x,64*w+__builtin_ctzll(bits)});
        }
    };
    for(int x=0;x<H;x++)take(x,0,A+x);
    printf("initial candidates = %zu\n",todo.size()); fflush(stdout);
    while(!todo.empty()){
        auto [x,b]=todo.back();
        todo.pop_back();
        ++visited;
        if(x>far){far=x;far_b=b;}
        if(x>=W-H){
            puts("Inconclusive: the opposite boundary was reached.");
            return 1;
        }
        for(int i=-H;i<=H;i++)take(x+i,b+lo[i+H],b+hi[i+H]);
    }
    printf("A=%d W=%d D=%d visited=%lld columns=%d max_a=%d attained_at_b=%d\n",
           A,W,D,(long long)visited,made,A+far,far_b);
    printf("No crossing. Every point reachable from 0 has a <= %d after folding.\n",A+far);
}
