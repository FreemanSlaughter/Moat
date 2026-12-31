#include "wide.h"

#include <random>
#include <ctime>
#include <cassert>
#include <cstdio>
#include <vector>
using u128=__uint128_t;
using u64=uint64_t;

struct Batch {u128 n[16];};
bool ref(u128 m) {
    u128 r=1;
    for(int j=79;j>=0;--j) {
        u128 t=(r*(r>>40))%m;
        r=((t<<40)+r*(r&((u128(1)<<40)-1)))%m;
        if(((m-1)>>j)&1) {r+=r;if(r>=m)r-=m;}
    }
    return r==1;
}
int main() {
    std::mt19937_64 gen(1234567);
    std::vector<Batch> test(4096);
    for(int i=0;i<4096;++i) for(int j=0;j<16;++j) {
        u128 n=(u128(gen())<<64)+gen();
        int b=80;
        if(i<1024)b=66;
        if(i>=2048&&i<3072)b=2+gen()%79;
        n=(n&((u128(1)<<b)-1))|1;
        if(i>=3072)n=(u128(1)<<80)-1-2*((i-3072)*16+j);
        test[i].n[j]=n==1?3:n;
    }
    unsigned cnt=0;
    for(auto &b:test) {
        unsigned mask=pass2(b.n);
        cnt+=__builtin_popcount(mask);
        for(int j=0;j<16;++j) if(ref(b.n[j])!=bool((mask>>j)&1)) {
            printf("Mismatch %lx%016lx mask %u j %d\n",u64(b.n[j]>>64),u64(b.n[j]),mask,j);return 1;
        }
    }
    printf("checked %zu, passed %u\n",16*test.size(),cnt);
    constexpr int I=12;
    for(int j=0;j<3;++j) {
        auto start=clock();
        u64 sum=0;
        for(int r=0;r<I;++r) {
            asm volatile("":::"memory");
            for(auto &b:test) sum+=pass2(b.n);
        }
        auto end=clock();
        printf("sum %lu %.2f ns/value\n",sum,1.e9*(end-start)/CLOCKS_PER_SEC/(I*test.size()*16));
    }
}
