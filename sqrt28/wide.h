#pragma once
#include <cstdint>
#include <immintrin.h>

// pass2(n) tests all 16 odd inputs 1 < n[j] < 2^80 with AVX512IFMA.
// Bit j of the result is one exactly when 2^(n[j]-1) = 1 mod n[j].
// This is a necessary but insufficient primality condition. Pad with 3.
//
// Each lane represents a two-digit number X=(x mod R)+R*y in radix
// R=2^52. IFMA uses just the lowest 52 bits of each multiplicand.
// Its accumulator and these vector additions fit in signed 64 bits.
namespace fermatwide {
using V = __m512i;
using u128 = __uint128_t;
using u64 = uint64_t;
inline V lo(V a,V b,V c) {return _mm512_madd52lo_epu64(a,b,c);}
inline V hi(V a,V b,V c) {return _mm512_madd52hi_epu64(a,b,c);}
inline V top(V a) {return _mm512_srli_epi64(a,52);}
constexpr u64 R=u64(1)<<52;
struct Core {
    V m0,m1,inv,one0,one1,x,y;
    void init(const u128 *n) {
        alignas(64) u64 m[8],h[8],a[8],b[8];
        for(int k=0;k<8;k++){
            u128 d=(u128(1)<<104)%n[k];
            m[k]=u64(n[k])&(R-1);h[k]=n[k]>>52;
            a[k]=u64(d)&(R-1);b[k]=d>>52;
        }
        m0=_mm512_load_si512(m);m1=_mm512_load_si512(h);
        one0=x=_mm512_load_si512(a);one1=y=_mm512_load_si512(b);
        // inv*(-m0)=1 mod R after doubling the precision five times.
        V z=_mm512_setzero_si512(),two=_mm512_set1_epi64(2);
        inv=z-m0; // inverse of -m0 mod 8
        for(int j=0;j<5;++j) inv=lo(z,inv,lo(two,inv,m0));
    }
    // If P is the processed prefix of the exponent, maintain
    // X = 2^P R^2 mod m and X < 4m. To square, choose Q in [0,R^2)
    // with X^2 + Qm divisible by R^2. Then (X^2 + Qm)/R^2 < 2m
    // since X^2 < 16m^2 < R^2*m. A bit of one doubles this value.
    inline void step(__mmask8 bit) {
        V z=_mm512_setzero_si512(),r=_mm512_set1_epi64(R-1);
        // X^2 = a + bR + cR^2 + dR^3. Here 2y < 2^31 < R.
        V xy=y+y;
        V a=lo(z,x,x);
        V b=lo(hi(z,x,x),x,xy);
        V c=hi(lo(z,y,y),x,xy);
        V d=hi(z,y,y);
        // q0 cancels a mod R. The carry from adding the missing
        // low digit of q0*m0 is ceil(a/R). Likewise for q1 below.
        V q0=lo(z,a,inv);
        V acc=top(r+a);
        b+=lo(hi(acc,q0,m0),q0,m1);
        c=hi(c,q0,m1);
        V q1=lo(z,b,inv);
        c+=top(r+b); // ceil(b/R) after adding low(q1*m0)
        c+=lo(hi(z,q1,m0),q1,m1);
        d=hi(d,q1,m1);
        x=_mm512_mask_add_epi64(c,bit,c,c);
        y=_mm512_mask_add_epi64(d,bit,d,d)+top(x);
    }
    unsigned result() {
        V mask=_mm512_set1_epi64(R-1);
        // Final exponent bit is zero, thus X < 2m. Check both
        // representatives of R^2 mod m in [0,2m).
        V sum=one0+m0;
        V a=((x&mask)^one0)|(y^one1);
        V b=((x^sum)&mask)|(y^(one1+m1+top(sum)));
        return _mm512_cmpeq_epi64_mask(_mm512_min_epu64(a,b),_mm512_setzero_si512());
    }
};
}
inline unsigned pass2(const __uint128_t (&n)[16]) {
    using namespace fermatwide;
    Core a,b;
    a.init(n);b.init(n+8);
    // n and n-1 differ only in bit 0 since n is odd.
    u64 highbits=0;
    for(auto v:n) highbits|=u64(v>>52);
    for(int j=63-__builtin_clzll(highbits|1);j>=0;--j) {
        V t=_mm512_set1_epi64(1ull<<j);
        a.step(_mm512_test_epi64_mask(a.m1,t));
        b.step(_mm512_test_epi64_mask(b.m1,t));
    }
    for(int j=51;j>=1;--j) {
        V t=_mm512_set1_epi64(1ull<<j);
        a.step(_mm512_test_epi64_mask(a.m0,t));
        b.step(_mm512_test_epi64_mask(b.m0,t));
    }
    a.step(0);b.step(0);
    return a.result()|(b.result()<<8);
}
