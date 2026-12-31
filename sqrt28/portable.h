#pragma once
#include <cstdint>
// Replacement for wide.h on machines without AVX-512 IFMA.
// All moduli are odd and in (1,2^80). Every product below fits in 128 bits.
inline unsigned pass2(const __uint128_t (&n)[16]) {
    using U = __uint128_t;
    unsigned mask = 0;
    for (int j=0;j<16;++j) {
        U r=1;
        for(int i=79;i>=0;--i) {
            U hi = r*(r>>40)%n[j];
            r=((hi<<40)+r*(r% (U(1)<<40)))%n[j];
            if(((n[j]-1)>>i)&1) r=2*r%n[j];
        }
        if(r==1) mask|=1u<<j;
    }
    return mask;
}
