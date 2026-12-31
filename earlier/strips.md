# A restriction on long walks, valid for every fixed jump bound

**Claim.** Fix a step bound $K>0$. The diameter of any walk on Eisenstein
primes contained in a straight strip of width $W$ is at most
$\exp(C_K(W+1))$. The constant is uniform in the position and direction
of the strip. In particular, every sufficiently long walk of diameter
$L$ must spread out by at least $c_K\log L$ in *every* direction.
One can allow the origin as an extra vertex.

This argument gives a width-dependent estimate using elementary geometry
and a sieve. The [quadratic-field theorem](../LITERATURE.md) gives a bound
depending only on $K$ even without a strip restriction.

## A short sieve estimate

Write $N(a+b\omega)=a^2-ab+b^2$, with $\omega=e^{2\pi i/3}$.
Use only rational primes $p\equiv1\pmod 3$, called split primes below.
For any translate of a square of $H\times H$ lattice points in $(a,b)$
coordinates, at most $O(H^2/\log H)$ points have norm free of split
prime factors $p\le H$. The estimate is uniform in the translation.

Here are details to make the uniformity explicit. Let $d$ range over
squarefree products of split primes, including 1. The fraction of classes
modulo $p$ with zero norm is $g(p)=(2p-1)/p^2$ because they form two
distinct lines. Extend $g$ multiplicatively. By the Chinese remainder
theorem and counting points in each residue class the number with
$d\mid N$ is
$$H^2 g(d)+O(Hd+d^2).$$
Put $T=H^{1/10}$, define $h$ multiplicatively by
$h(p)=g(p)/(1-g(p))$, and set $G=\sum_{d\le T}h(d)$.
Then $G\gg\log H$. Indeed the full product of $1+h(p)$ for split
$p\le T^\delta$ has order $\log(T^\delta)$ by Mertens' theorem in
progressions. On its expansion, the weighted mean of $\log d$ is
$\sum_{p\le T^\delta}g(p)\log p=O(\delta\log T)$, so for a sufficiently
small fixed $\delta>0$ at least half the weight has $d\le T$.

For $d\le T$ take weights
$$
\lambda_d g(d)=G^{-1}\sum_{d\mid l,\ l\le T}\mu(l/d)\mu(l) h(l).
$$
They satisfy $\lambda_1=1$ and $|\lambda_d|\le 1/g(d)\le d$.
The square of $\sum_{d\mid N,\ d\le T}\lambda_d$ majorizes the
indicator in question. On summation the main coefficient of $H^2$ is
$$
\sum_{d,e\le T}\lambda_d\lambda_e g([d,e])
=\sum_{l\le T}\frac1{h(l)}
  \left(\sum_{l\mid d,\ d\le T}\lambda_d g(d)\right)^2
=1/G.
$$
The first equality expands $1/g(\gcd(d,e))$ over common divisors.
The second uses Möbius inversion. The total error is
$O(HT^6+T^8)$, proving the estimate.

## Blocking a strip

It suffices to consider integer $W$ sufficiently large in terms of $K$,
since narrower strips can be enlarged. Start at any vertex $z$. Let $u$
be a unit vector along the strip, with either orientation. Use subscripts
$\parallel,\perp$ for signed coordinates along and across $u$. Put
$$
F=\{f\in\mathbb Z[\omega]: |f_\parallel|\le K,\quad
|f_\perp|\le 2W+1\}.
$$
Disjoint radius-$1/2$ disks give $|F|=O_K(W)$. Choose $y$ in a square
of side $H=\lfloor W/3\rfloor$ in lattice coordinates starting at $z$,
so $|y-z|\le W$. By averaging the sieve estimate over this square for
each $f$, there is a choice of $y$ for which only $O_K(W/\log W)$
offsets $f\in F$ have $N(y+f)$ free of split prime divisors $p\le H$.

Assign each such remaining offset its own distinct split prime in
$(H,B_K W]$. A fixed sufficiently large $B_K$ works by the prime number
theorem in arithmetic progressions. Let $M$ be the product of these
assigned primes and all split primes up to $H$. Then
$\log M\asymp_K W$.

There is a primitive lattice vector $v$ with
$$
v_\parallel\ge 1/2,\qquad |v_\perp|\le 1/(4M),\qquad |v|=O(M).
$$
Indeed the perpendicular projections of the $(n+1)^2$ lattice points
with both coordinates from 0 through $n$ lie in an interval of length
at most $2n$. Subtract two with closest projections, taking $n=10M$,
divide by the gcd of the two lattice coordinates, and choose the sign.
A nonzero lattice vector has length at least 1.

Require an integer $t$ to be zero modulo every small split prime
$p\le H$. For each assigned $p$, at least one of the two zero-norm
lines modulo $p$ does not contain $v$, since its coordinates are coprime.
Thus for a suitable residue of $t$ modulo $p$, the point $y+f+tv$
lies on that line. The Chinese remainder theorem gives a single class
modulo $M$ satisfying all requirements.

Take its representative $t_0$ in $[M,2M)$ and consider $t_0,t_0+M$.
The two possible centers $c=y+tv$ are at least $M$ apart, so choose one
with $|c|\ge M/2$. Every $c+f$, $f\in F$, has norm divisible by a
split prime at most $B_K W$, and length greater than $\sqrt{B_K W}$
for sufficiently large $W$. Hence none is an Eisenstein prime. Indeed
an Eisenstein prime has rational prime norm or norm equal to the square
of an inert prime. None of these points is zero either.

Now $|(c-z)_\perp|\le W+1$, and $K<(c-z)_\parallel=O(M^2)$.
Every lattice point in the strip within longitudinal distance $K$ of
$c$ is among the excluded $c+F$. A walk starting at $z$ with steps at
most $K$ cannot pass the longitudinal coordinate of $c$, since its
first vertex at or beyond that coordinate would be excluded.
Apply this in both orientations to obtain the claimed diameter bound.
