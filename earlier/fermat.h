#pragma once
#include <cstdint>

// Input: B odd integers, 1 < n < 2^60. Output: bit j iff 2^(n_j-1) = 1 mod n_j.
// Every prime passes. The caller can keep all pseudoprimes.
template<int B>
inline unsigned pass2(const uint64_t (&n)[B]) {
    using u64=uint64_t;
    using u128=__uint128_t;
    static_assert(B>0 && B<=32);
    u64 inverse[B], one[B], r[B];
    for(int j=0;j<B;j++) {
        u64 m=n[j], inv=m; // m^2 = 1 mod 8
        for(int k=0;k<5;k++) inv*=2-m*inv; // doubles correct inverse bits
        inverse[j]=inv;
        one[j]=r[j]=(-m)%m; // R mod m, where R=2^64
    }
    for(int k=59;k>=0;k--) {
        #pragma GCC unroll 32
        for(int j=0;j<B;j++) {
            u64 m=n[j];
            // Invariant: r < 4m, r = 2^(prefix of m-1) * R mod m.
            u128 z=u128(r[j])*r[j]; // z < 16m^2 < Rm
            u64 q=u64(z)*inverse[j];
            // Since z and qm have the same low word,
            // d = m + (z-qm)/R is in (0,2m).
            u64 d=m+u64(z>>64)-u64((u128(q)*m)>>64);
            r[j]=d<<(((m-1)>>k)&1);
        }
    }
    unsigned bits=0;
    for(int j=0;j<B;j++) { // last exponent bit zero, hence r < 2m
        if(r[j]==one[j] || r[j]==one[j]+n[j]) bits|=1u<<j;
    }
    return bits;
}
