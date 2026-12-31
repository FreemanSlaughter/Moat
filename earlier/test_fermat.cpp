#include "fermat.h"
#include <cassert>
#include <cstdio>
#include <ctime>
#include <random>
#include <vector>
using u64 = uint64_t;
static bool ref(u64 n){
    if(n==1) return false;
    u64 r=1;
    for(int k=63-__builtin_clzll(n-1); k>=0;--k) {
        r=(__uint128_t(r)*r)%n;
        if((n-1)>>k&1){r+=r;if(r>=n)r-=n;}
    }
    return r==1;
}
template<int B> void test(const std::vector<u64>& nums,const std::vector<bool>& answers){
    auto start=clock();
    for(size_t i=0;i<nums.size();i+=B){
        u64 batch[B];
        for(int j=0;j<B;++j)batch[j]=nums[i+j];
        auto mask=pass2(batch);
        for(int j=0;j<B;++j)assert(answers[i+j]==bool((mask>>j)&1));
    }
    printf("batch %d %.1f ns/candidate\n",B,1.e9*(clock()-start)/CLOCKS_PER_SEC/nums.size());
}
int main(){
    std::mt19937_64 gen(79);
    std::vector<u64> nums(262144);
    std::vector<bool> answers(nums.size());
    for(int round=0;round<4;round++){
        for(int i=0;i<int(nums.size());i++) {
            u64 n;
            if(round==0) n=2*i+3;
            if(round==1) n=(1ull<<60)-1-2*i;
            if(round==2) n=2*(gen()%(1ull<<50))+47000000000000001ull;
            if(round==3) n=(gen()&((1ull<<(1+gen()%60))-1))|1;
            nums[i]=n==1?3:n;
        }
        if(round==0) {
            nums[0]=(1ull<<60)-1;
            nums[1]=3;
            nums[2]=341;
        }
        printf("round %d\n",round);
        auto start=clock();
        for(int i=0;i<int(nums.size());i++) answers[i]=ref(nums[i]);
        printf("ref %.1f ns/candidate\n",1.e9*(clock()-start)/CLOCKS_PER_SEC/nums.size());
        test<1>(nums,answers);
        test<2>(nums,answers);
        test<4>(nums,answers);
        test<8>(nums,answers);
        test<16>(nums,answers);
    }
}
