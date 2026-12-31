# Finite certificates for Eisenstein moats

Use the convention in [Prasad, *Walks on Primes in Imaginary Quadratic Fields*, §1.1](https://arxiv.org/abs/1412.2310).
A $k$-moat prevents an unbounded walk with every jump of length **at most** $k$.
Adjoin the origin as a starting point. The arguments work just as well if
one starts at any small prime inside the barrier.

**Updated result.** The [larger computation](../sqrt28/README.md) proves a $\sqrt{28}$-moat with an explicit radius bound valid for all jump limits strictly below $\sqrt{31}$. See the [literature notes](../LITERATURE.md) for the general theorem. The material below records earlier calculations.

**Earlier result.** With jumps of length at most $\sqrt{27}$, every walk from
0 on Eisenstein primes stays within radius **1,000,001,896**.
Distances squared are integral, so this excludes every jump bound
strictly below $\sqrt{28}$. The later computation also covers equality at $\sqrt{28}$.

| Squared jump limit $D$ | First row $A$ | Rows $W$ | Candidate visits | Last index $m$ | First exit band index $W-h$ |
|---:|---:|---:|---:|---:|---:|
| 19 (independent basis) | 3,000,000 | 2,048 | 9,835,109 | 741 | 2,043 |
| 21 | 80,000,000 | 8,000 | 209,833,548 | 2,463 | 7,995 |
| 25 | 150,000,000 | 8,000 | 467,651,134 | 2,461 | 7,995 |
| 27 | 1,000,000,000 | 8,192 | 2,059,612,548 | 1,896 | 8,186 |

The last test covered 3,815 overlapping sections and included 7,226,654,779
Fermat tests. The sum of the visit counts includes possible repeats
between sections. The candidate sets can include composites. In
particular the counts are not counts of distinct primes reachable from 0.
The run logs are `result19.txt`, `result21.txt`, `result25.txt` and
`result27.txt`. The earlier trial at squared limit 27 near
220,000,000 was inconclusive. The new test uses a farther strip.

## Why a strip computation proves a global obstruction

Let $\omega=\exp(2\pi i/3)$. Use the symmetries given by units and
complex conjugation. Fold every point separately into the angular sector
$[0,\pi/6]$. This preserves norms and primes and cannot increase any
distance. Indeed the map on angles is distance to the nearest multiple
of $\pi/3$, a 1-Lipschitz function for angular distance on the circle.
Use the cosine rule. Consecutive equal images can be suppressed.

The folded points $a+b\omega$ satisfy $0\le 2b\le a$. For jumps of
squared length at most $D$, set $h=\lfloor\sqrt{4D/3}\rfloor$. Since
$$
i^2-ij+j^2=(j-i/2)^2+3i^2/4,
$$
both coordinates change by at most $h$. Also
$3a^2/4\le |a+b\omega|^2\le a^2$.

Use all the candidates with $A\le a<A+W$ in the folded sector.
Start a graph search from **all** candidates on the first $h$ rows.
A path to $a\ge A+W$ would have a first such exit. After its last
visit to $a<A$ before that exit, the path would have to go from the
first $h$ rows to the last $h$ rows inside the strip. Thus if the search
finishes with greatest reached row index $m<W-h$ (numbering from 0),
the entire original component lies in the disk $|z|\le A+m$.
This does not assert that the component actually reaches that radius.

## The computation at squared jump limit 27

[Read the three-page proof and figure](output/pdf/eisenstein-moat.pdf).

The new program is `sections.cpp`, with `fermat.h`. It checks all 96
nonzero displacements in the norm ball of radius $\sqrt{27}$. The
horizontal and vertical coordinate changes both have absolute value
at most six. For a fixed change in $a$, valid changes in $b$ form an
integer interval because the norm is a convex quadratic. The program
includes the change $(0,0)$ as well. A site is deleted from consideration
on discovery, so this extra lookup has no effect.

### Coverage of the strip

Put $A=10^9$, $W=8192$, $h=6$, $L=131072$, and $P=8192$. The search for
section $k$ uses all seeds in

$$
A\le a<A+h,\qquad kL\le b<(k+1)L,\qquad 0\le 2b\le a.
$$

Since a seed has $b\le\lfloor (A+5)/2\rfloor =500000002$, all seeds are
covered by $k=0,\ldots,3814$. From these seeds, all connected candidates
are explored within the strip, permitting $b$ to extend by $P$ on
either side of its seed interval. Each section has independent storage
for discovered sites. A vertex reachable from two groups of seeds may
be counted twice.

Set $l=\max(0,kL-P)$ and $u=(k+1)L+P$. A section reports an inconclusive
result if any reached vertex satisfies any of the following conditions.

- $a\ge A+W-h$
- $b\ge u-h$
- $l>0$ and $b<l+h$

The sector itself includes $b=0$. All other artificial sides are guarded
by the full maximum jump in that coordinate. Passing the test proves that
no path from this section's seeds can first leave by a side or by the
outer edge. A path returning to $a<A$ is handled by the last-entry
argument above. The program checks the actual path propagation, so it
does not assume that adjacent sections are disconnected.

### One-sided test for primality

For $b>0$ a prime in the sector has prime norm $n=a^2-ab+b^2$.
Reject norms divisible by any prime $p\le700$. They exceed that cutoff
by many orders of magnitude. When $p\nmid a$, the residues to clear are
$b\equiv da\pmod p$ with $d^2-d+1\equiv0\pmod p$. If $p\mid a$, the bad
residue is $b\equiv0\pmod p$, also included by the same rule when roots
exist. The primes with no roots are precisely $p\equiv2\pmod3$. For them
mark only simultaneous multiples of $p$. For $b=0$, replace this rule
with the requirements that $a$ be odd and $a\equiv2\pmod3$, and take
$n=a$ instead. All possible axis primes here satisfy these conditions.

In both cases apply $2^{n-1}\equiv1\pmod n$. Every prime passes, so any
extra vertices from pseudoprimes only make the test harder to pass.
Numbers are batched for speed, with the final batch padded and the
padding ignored. The graph search drains the pending tests and the list
of reached vertices before declaring success.

### Arithmetic in fermat.h

All tested $n$ are odd, greater than one and strictly less than $2^{60}$
since $n\le(A+W)^2$. Set $R=2^{64}$. The inverse $v$ of $n$ modulo $R$
is computed by starting from $v=n$ (correct modulo 8) and repeating
$v\gets v(2-nv)$ five times with unsigned wraparound. Each step squares
the error $1-nv$, so the result is correct modulo $R$.

Process the 60 bits of $n-1$ from the top, maintaining $0\le r<4n$ and
$r\equiv R2^e\pmod n$ for the exponent prefix $e$. Initially $r=R\bmod n$.
Put $z=r^2$, $q=zv\bmod R$ and $d=n+(z-qn)/R$. The low words of $z$ and
$qn$ agree, so the quotient is the difference of the high words. Both
products are below $Rn$ since $16n^2<Rn$. Thus $0<d<2n$ and
$d\equiv r^2/R\pmod n$. For input bit $t$ set $r=2^t d$. This preserves
the invariant and incorporates the next bit. The final bit is zero, so
$r<2n$ at completion, and only $R\bmod n$ and $(R\bmod n)+n$ pass.
All full products use unsigned 128-bit arithmetic.

### Reproduce the squared limit 27

On 64-bit Linux with GCC and OpenMP, run the following in this directory.

```sh
g++ -O3 -march=native -std=c++17 -fopenmp sections.cpp -o sections
g++ -O3 -std=c++17 reference27.cpp -o reference27
g++ -O3 -march=native -std=c++17 test_fermat.cpp -o test_fermat
./test_fermat
export OMP_NUM_THREADS=4
./sections 1000000000 8192 131072 8192 0 0 > rerun.txt
python3 check27.py --rerun rerun.txt --reference ./reference27
```

The last two numerical arguments are the first section and the exclusive
end index. Use zero for the end to process all remaining sections.
For example, to check the deepest section alone, use `2980 2981` for
those arguments. A partial run only certifies the indicated seed interval.

`result27.txt` records one line per section in increasing order. Fields
are the section index, status, greatest row index, a corresponding $b$,
candidate visits, Fermat tests, 1024-site blocks generated and cumulative
elapsed seconds. `check27.py` with no arguments checks the saved log
and the independent sample for internal consistency. The command above
also compares a full rerun with the saved results, ignoring timings.

The independent `reference27.cpp` uses a byte per site, a queue, all 96
nonzero displacements individually, direct trial division of each norm
by the small primes and ordinary modular exponentiation. Its output
columns are section index, greatest row index, candidate visits and
Fermat tests. `reference27.txt` gives the sample including both ends of
the sector and a section achieving the maximum. `test_fermat.cpp`
compares the arithmetic in the fast filter with direct modular reduction
on 1,048,576 inputs, at five different batch sizes.

## Previous runs at squared jump limits 21 and 25

### Candidate test in sparse.cpp

The only axis in this sector on which an associate of a rational prime
can lie is $b=0$. Keep exactly the rational primes $a\equiv2\pmod 3$
there. Everywhere else a prime must have a rational prime norm
$n=a^2-ab+b^2$. This is the standard splitting criterion in the
Eisenstein integers. Equivalently, a prime divides its own norm, so
divides some rational prime $p$. Taking norms shows it has norm $p$
or is associated to $p$, the latter possible only for inert $p$.

* On rows $0\le a-A<T$, the program sieves by rational primes up to
  $A+W$. Every norm here is larger than this cutoff. For $p=3$ and
  $p\equiv1\pmod 3$, mark the progressions $b\equiv da\pmod p$
  for the roots of $d^2-d+1$. For $p\equiv2\pmod 3$ mark points
  with both coordinates divisible by $p$. Restore the correct axis
  bits. As $\sqrt n\le a$, this sieve is exact.
* Farther out, when a site is first queried, use small divisors and
  the necessary condition $2^{n-1}\equiv1\pmod n$ for an odd prime.
  The square in modular exponentiation uses 128-bit arithmetic.
  Pseudoprimes can only add points and make the no-crossing test harder.
  There is no probabilistic assumption.

The following pseudocode specifies the search independently of bit packing.
The dense part uses bits for unvisited candidates and the sparse part
records which sites have already been tested.

```
offer(a,b):
    if a < A or b < 0 or 2*b > a or already tested: return
    mark (a,b) tested
    if candidate(a,b): push (a,b)

for a in A,...,A+h-1:
    for b in 0,...,floor(a/2): offer(a,b)
while stack nonempty:
    pop (a,b)
    if a >= A+W-h: report inconclusive and halt
    for i,j in [-h,h] with i*i-i*j+j*j <= D:
        offer(a+i,b+j)
report PASS
```

The implementation drains the stack after each seed. This changes only
the order of exploration. For each fixed $i$ the valid $j$ form an
interval, so they can be extracted together.

### Reproduction of earlier runs

Use a 64-bit Linux environment with GCC and OpenMP. Run the cases
sequentially. The large test needs several GB of memory. The parameters
are $A,W,D,T$ in that order. The output field `last` gives $m$,
`arg` gives a corresponding $b$, and `outer` counts reached candidates
with $a-A\ge T$. Timing depends on the machine.

```sh
g++ -std=c++17 -O3 -march=native -fopenmp sparse.cpp -o moat
python3 check.py ./moat
export OMP_NUM_THREADS=4
./moat 80000000 8000 21 384
./moat 150000000 8000 25 800
```

The small checks use trial division and explicit neighbor enumeration.
A separate quick way to refute optimality of 4 is to compile and run
`eisen19.cpp` as indicated in its header. This independent calculation
uses the basis $1,\exp(i\pi/3)$, hence $0\le b\le a$ and the **plus**
sign in the quadratic form. It uses only an exact sieve. For $D=19$
it obtains $m=741<2048-5$ with $A=3{,}000{,}000$.

See [strips.md](strips.md) for a separate theoretical result about walks in
straight strips of arbitrary orientation.

## From a graph obstruction to a geometric barrier

Let $C$ be the bounded component containing 0 at the tested step size
$\sqrt D$, and let $E$ be the first integer above $D$ represented by
the displacement norm. Every prime outside $C$ is at least $\sqrt E$
from every point of $C$. Choose a radius $r$ strictly between
$\sqrt D/2$ and $\sqrt E/2$. The union of the closed disks of radius
$r$ centered on $C$ has connected interior because consecutive disks
along each allowed walk overlap. Every boundary point is at distance
$r$ from $C$ and at least $\sqrt E-r$ from all exterior primes.
The outer boundary therefore gives a separating contour with an open
prime-free neighborhood of radius $r$. If a simple contour is wanted,
choose a generic $r$ in this interval so that no three boundary circles
meet and no two are tangent. Finitely many exceptional radii suffice to
exclude these coincidences.
