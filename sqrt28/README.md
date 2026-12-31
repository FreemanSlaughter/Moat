# A $\sqrt{28}$ moat for Eisenstein primes

**Computer-assisted theorem.** Every walk starting at the origin and
stepping on Eisenstein primes with jumps of length at most $\sqrt{28}$
stays at distance **strictly less than 8,000,000,157** from the origin.
The same bound holds for every jump limit strictly below $\sqrt{31}$.

[Read the illustrated proof](output/pdf/eisenstein-moat-28.pdf).

The strip search alone gives a radius of 8,000,003,259. A second pass
over one section sharpens it. Neither number is claimed to be the exact
radius of the origin component. A [general theorem for quadratic
fields](../LITERATURE.md) separately implies finiteness for every fixed
jump limit. Here the units are at distance 1 from 0 and equality is
allowed at the jump limit.

## Proof

Write $\omega=(-1+i\sqrt3)/2$ and
$N(a+b\omega)=a^2-ab+b^2$. Fold the plane into the sector
$0\le\arg z\le\pi/6$ using units and conjugation. This preserves norms
and primes. The new angle equals angular distance to the nearest multiple
of $\pi/3$, a 1-Lipschitz function on the circle. Hence the cosine rule
shows that folding cannot increase a jump. Fix 0 and delete consecutive
repetitions as needed.

The sector has $0\le2b\le a$ and $3a^2/4\le N(a+b\omega)\le a^2$.
For a jump $(i,j)$ of squared length at most 28,

$$
3i^2/4\le (j-i/2)^2+3i^2/4=i^2-ij+j^2\le28.
$$

By symmetry both coordinates change by at most 6. The program includes
all 108 nonzero displacements, including (6,2), and the harmless zero
displacement. For fixed $i$ the allowed $j$ form an integer interval.

Use $A=8{,}000{,}000{,}000$ and $W=12{,}288$ and work inside the strip
$A\le a<A+W$. Number rows by $r=a-A$. Suppose a folded walk starting
at 0 first exits to $a\ge A+W$. After the last previous visit to $a<A$
it must enter the strip in rows 0 through 5, and stay in it until reaching
one of the last six rows, starting at row 12,282.

Partition possible entry sites by $b\in[kL,(k+1)L)$ with $L=65{,}536$.
Since $0\le b\le\lfloor(A+5)/2\rfloor=4{,}000{,}000{,}002$, the
indices $k=0,\ldots,61{,}035$ cover all possible seeds. In each section
start with **all** candidate sites in its seed interval on rows 0 to 5.
The section search allows a horizontal margin $P=12{,}288$ on each side,
so its full range is $l\le b<u$ where
$l=\max(0,kL-P)$ and $u=(k+1)L+P$. Restrict to the sector throughout.
The verifier returns inconclusive on reaching any site satisfying

- $r\ge W-6$,
- $l>0$ and $b<l+6$, or
- $b\ge u-6$.

Thus it cannot overlook a continuation across an artificial side. The
sector's true side at $b=0$ is included. Each section therefore tests every
path starting in its seed interval up to the first possible exit. If a path
returns to $a<A$, it is covered by the last-entry argument.

The computation passed all 61,036 sections. The largest reached row was
**3,259** in section **12409**, at $b=813,289,966$. Since 3,259 is less than 12,282,
no path crosses the strip. The same argument applied to any visited point
of the strip gives $|z|\le a\le A+3,259$. The bound need not be attained.
There were 24,147,101,151 candidate visits and 93,262,282,605 Fermat tests. The visit count
includes repeats across overlapping regions and may include composites.

For the last implication, a squared distance is a square modulo 3 because
$N(i+j\omega)\equiv(i+j)^2\pmod 3$. This excludes 29. If $N$ is even
then both coordinates are even, so $4\mid N$, excluding 30. The next
possible value is $N(6+\omega)=31$. Equivalently, every prime outside
the bounded component containing 0 is at least $\sqrt{31}$ from every
vertex inside it.

## Sharpening the radius

The largest row and the largest Euclidean distance can occur in different
sections. In the folded sector $0\le b\le a/2$,

$$
|a+b\omega|^2=a^2-b(a-b)\le a^2-ab/2\le(a-b/4)^2.
$$

For every section $k\ge1$ even the padded left edge has
$b\ge L-P=53{,}248$. Throughout the strip $a\le A+12{,}287$.
Thus every site in these sections has modulus at most
$A+12{,}287-13{,}312=A-1{,}025$. Points before the strip have
$|z|\le a<A$ as well.

Only section 0 can contribute a larger radius. The
[reference search](reference28.cpp) with the `--radius` option enumerated
its 399,001 reached candidates and maximized the squared modulus over
them, including axis sites. The [recorded maximizer](radius28.txt) is
$(a,b)=(8{,}000{,}000{,}183,54)$. Consequently every reachable $z$
satisfies

$$
|z|^2\le 64{,}000{,}002{,}496{,}000{,}026{,}523
=8{,}000{,}000{,}156^2+2{,}187
<8{,}000{,}000{,}157^2.
$$

The candidate attaining this upper bound need not be reachable from 0.

## One-sided candidate test

An Eisenstein prime divides its own norm and so divides a rational
prime $p$. Taking norms shows that it has norm $p$ or is associated to
$p$. In the latter case $p$ must be inert ($p\equiv 2\pmod3$), and
the only associate in the sector lies on $b=0$.

* For $b>0$ set $n=a^2-ab+b^2$. Reject divisibility by any prime
  $p\le700$ because $n\ge3A^2/4>700$. The sieve clears $b\equiv da$
  modulo $p$ for every root $d^2-d+1\equiv0$. If $p\nmid a$, this
  follows by division by $a^2$. If $p\mid a$, only $p\mid b$ is bad,
  already covered when there is a root. For primes with no root, exactly
  those $p\equiv2\pmod3$, the sieve clears simultaneous multiples.
* On $b=0$ replace that rule with the requirements that $a$ be odd
  and $a\equiv2\pmod3$, and use $n=a$.

Finally require $2^{n-1}\equiv1\pmod n$. All possible primes pass by
Fermat's little theorem. Retaining any pseudoprime can only add paths,
so the proof does not rely on a probable-prime error rate.

The algorithm explores neighbors of every reached site, marking tested
sites just once per section. It drains all pending tests including an
incomplete final batch. The fast implementation uses 1,024-site sieve
blocks and a stack. The independent one uses one byte per site, a queue,
trial division of the individual norms and explicit jump enumeration.

## Verifying the arithmetic

All moduli $n$ in this run are odd with $1<n<2^{66}$. In `wide.h` the
16 simultaneous tests use 52-bit digits in base $R=2^{52}$. The value
$X$ represented by the current pair $(x,y)$ is $(x\bmod R)+Ry$.
The invariant after processing a prefix $e$ of the bits of $n-1$ is

$$
X\equiv 2^e R^2\pmod n,\qquad 0\le X<4n.
$$

Initially $X=R^2\bmod n$. The code computes $v=-1/n\pmod R$ by
starting with $-n$ (correct modulo 8) and applying $v\gets v(2+nv)$
five times, squaring the error $1+nv$ at each iteration.
For a square, take $q_0=vX^2\bmod R$, then
$q_1=v((X^2+q_0n)/R)\bmod R$. With $Q=q_0+Rq_1$ this gives

$$
T=(X^2+Qn)/R^2,\qquad 0\le T<2n.
$$

Indeed the low two digits cancel and $X^2<16n^2<R^2 n$.
Set $X=2^t T$ for the next bit $t$, preserving the invariant. The final
bit is zero, so the result passes precisely if $X$ is $R^2\bmod n$ or
that value plus $n$.

The IFMA instructions multiply the low 52 bits of each operand and add
the high or low digit to an accumulator. For the square, form the four
uncarried digits $a,b,c,d$ of $X^2$. To cancel digit $a$ the low digit
of $q_0n$ contributes exactly the complementary residue, so their carry
is $\lceil a/R\rceil$. Apply the same rule to updated digit $b$ for
$q_1$. The code then incorporates the remaining high products and
propagates the carry from $c$ after any doubling. Even for moduli below
$2^{80}$, $2y<2^{31}$ and the sums of fewer than 32 digits fit comfortably
in 64 bits. Norms, and the initial $R^2$ remainder, use unsigned 128-bit
arithmetic. The portable alternative uses direct modular arithmetic.

## Reproduce

Use GCC on 64-bit Linux, OpenMP, Python 3.8 or newer, and run these commands from
this directory. On systems without AVX-512 IFMA replace the first command
with `bash build.sh portable`. The portable version is slower.

```sh
bash build.sh
export OMP_NUM_THREADS=4
python3 resume.py 28 rerun
python3 check.py --logs rerun/run*.log --reference ./reference28
```

The first Python command saves chunks of 1,000 sections, with a final
short chunk. Repeat it to resume. For a single section use
`./sections28 8000000000 12288 65536 12288 12409 12410`. The two final
arguments give a half-open interval of section indices. Setting the last
argument to zero requests all remaining sections.

`result28.txt` concatenates the original logs including their headers and
summaries. Each section line gives its index, status, greatest row,
a corresponding $b$ **relative to the section's padded left edge**,
visits, Fermat tests, sieve blocks, and elapsed seconds in this chunk.
`check.py` checks coverage, extrema and counts from the individual
section records and compares the saved reference sample. With the
arguments above it also compares the full rerun and launches the
reference binary. `reference28.txt` lists section index, maximum row,
candidate visits and Fermat tests for the independently repeated sample.
The command `./reference28 --radius` repeats section 0 and appends the
absolute $a,b$ coordinates of the candidate of largest modulus. The
reference check also compares this output to `radius28.txt`. Checking
the saved logs alone cannot verify the underlying graph searches.

The additional test `g++ -O3 -march=native -std=c++17 testwide.cpp -o testwide && ./testwide`
compares the SIMD routine with an independent modular calculation on
65,536 inputs. The optional `note.py` typesets the PDF using Python,
ReportLab and DejaVu fonts. Run `python3 plot.py` to regenerate the
[section plot](rows.svg) using the Python standard library.

## Next possible jump

`sample31.txt` records exploratory searches at squared jump limit 31
from `bash probe.sh`. In particular, at $A=40{,}000{,}000{,}000$
twelve sampled sections passed, each with $L=16{,}384$ and $W=P=8{,}192$.
These probes do not count toward the full run, which uses $L=65{,}536$
and $W=P=12{,}288$. To explore the entire strip use `python3 resume.py 31 run31` after compiling.
The script requires all 305,176 sections to pass and reports incomplete
strips as inconclusive. No such full computation is claimed here.
