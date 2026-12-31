# Eisenstein moats in the literature

**Two questions have different answers.** For each fixed jump limit, must the walk stay in a finite set? Yes, by the quadratic-field theorem below. How far can the walk get for a given limit? That calls for quantitative work. This repository supplies a [reproducible upper bound](sqrt28/README.md) for every limit below $\sqrt{31}$. The exact radius at $\sqrt{28}$ is undetermined by this calculation.

## Why there is no largest moat

The key external result is [Renriviera, *Quadratic moat theorems in Lean*](https://github.com/Renriviera/quadratic-moats-lean/tree/0dee9f4b5e2ba6764bc5e8e4d6892691f9c6f485). The theorem [`QuadraticMoat.irreducible_components_uniformly_bounded`](https://github.com/Renriviera/quadratic-moats-lean/blob/0dee9f4b5e2ba6764bc5e8e4d6892691f9c6f485/QuadraticMoat/Main.lean#L123-L128) states that for each quadratic number field $K$ and each real distance bound $D$, there is a finite $B(K,D)$ bounding the **cardinality of every component** of the graph of irreducible elements of its ring of integers.

Here is the specialization, including the starting point.

1. For $K=\mathbb Q(\sqrt{-3})$ the ring of integers is $\mathbb Z[\omega]$, where $\omega=(-1+i\sqrt{3})/2$. It is norm-Euclidean, so the irreducibles are exactly the Eisenstein primes.
2. The [graph definition](https://github.com/Renriviera/quadratic-moats-lean/blob/0dee9f4b5e2ba6764bc5e8e4d6892691f9c6f485/QuadraticMoat/Model.lean#L16-L50) keeps associates distinct and joins distinct vertices at distance **at most** $D$. There is one complex place, so the Minkowski distance is ordinary complex distance up to a fixed normalization. Any such factor can be absorbed in $D$.
3. Fix a finite $k\ge0$. Only finitely many primes, say $m$, lie in the disk $|z|\le k$, since the lattice is discrete. Adjoining 0 can join at most those $m$ prime components. Its component has at most $1+mB(K,D)$ vertices with the corresponding $D$.

Thus every fixed $k$ admits a moat. The theorem even controls components far from the origin. Its statement gives no numerical value of $B$ to substitute into a radius calculation.

**Geometric interpretation.** Let $C$ be the finite component of 0, including 0. The minimum distance $\delta$ from $C$ to a prime outside it exists by lattice discreteness and exceeds $k$. Choose $k/2<r<\delta/2$. The disks of radius $r$ centered at vertices of $C$ overlap along edges, so their union is connected. Every point of its outer boundary lies at distance $r$ from $C$ and at least $\delta-r>r$ from every outside prime. The open $r$-neighborhood of that boundary is prime-free. This produces a separating barrier for arbitrarily large $k$ without requiring a concentric empty annulus.

**Verification and scope.** The links above pin commit `0dee9f4`. Its [verification workflow succeeded](https://github.com/Renriviera/quadratic-moats-lean/actions/runs/37924212244) and the [recorded axiom audit](https://github.com/Renriviera/quadratic-moats-lean/blob/0dee9f4b5e2ba6764bc5e8e4d6892691f9c6f485/logs/final-axioms.log#L16) lists `propext`, `Classical.choice` and `Quot.sound` for this theorem. The source and public verification records were inspected. The external Lean build was not rerun locally. The specialization above is a mathematical argument. The C++ calculation in this repository is separate from that formalization.

## A second route via binary forms

Kenta Kitamura's [*Gaussian moat variants and binary-form classification in Lean 4*](https://github.com/KitaKen1/erdos-952-binary-form-moat-classification/tree/56f51416cbda595331bd74fbff03bca99a1673c4) gives another route. Its [generalized theorem](https://github.com/KitaKen1/erdos-952-binary-form-moat-classification/blob/56f51416cbda595331bd74fbff03bca99a1673c4/lean/GeneralizedVariant.lean#L8-L34) precludes arbitrarily long injective walks with bounded coordinate steps on points where an irreducible homogeneous binary form of degree at least two takes nonzero values with a bounded number of distinct prime factors.

Take $F(X,Y)=X^2-XY+Y^2$. It is primitive and irreducible by its discriminant $-3$. Each Eisenstein prime has norm a rational prime or the square of one, so the budget of distinct prime divisors is one. A step $(u,v)$ of Eisenstein length at most $k$ satisfies

$$
u^2+v^2\le 2F(u,v)\le 2k^2,
$$

since $2F(u,v)-(u^2+v^2)=(u-v)^2$. Choose an integer $C>2k^2$ for the theorem's strict coordinate norm bound. An infinite component in this locally finite graph would contain arbitrarily long simple paths, contradicting the theorem. Adjoin 0 as above.

## Numerical comparisons

We follow the inclusive jump convention in [Siddharth Prasad, *Walks on Primes in Imaginary Quadratic Fields* (2014), §1.1](https://arxiv.org/abs/1412.2310). A $k$-moat rules out a walk to infinity with every jump of length at most $k$. The origin is an extra starting vertex, and all unit associates of primes are allowed.

| Source | Result and scope |
|---|---|
| [Prasad, Table 3, p. 9](https://arxiv.org/pdf/1412.2310#page=9) | Reports Eisenstein moats through $\sqrt{12}$, with farthest representative $20973+3518\omega$ at that limit. |
| [OEIS A401602](https://oeis.org/A401602) | Counts reachable Eisenstein primes with 0 adjoined as the starting point. The listed terms include the case of squared jump limit 13. |
| [Almaz Galimov, *Exact Eisenstein Moat Computation for Step Size k = sqrt(16) = 4*, Zenodo v2.0 (2026)](https://doi.org/10.5281/zenodo.25820153) | Reports **9,165,119,442** reachable primes and farthest representative $244449+60320\omega$, with norm $48{,}648{,}652{,}321$. These numbers come from the [archived record](https://api.datacite.org/dois/10.5281/zenodo.25820153). The GPU computation was not repeated here. |
| [Galimov, earlier dataset](https://doi.org/10.5281/zenodo.25267867) | At squared jump limit 19 the dataset reports a lower bound on the distance reached. Proving a moat requires an upper bound. |
| [This repository](sqrt28/README.md) | At squared jump limit 28, every reachable vertex has modulus below **8,000,000,157**. The method deliberately allows extra candidate vertices and extra starting points. Candidate visits cannot be compared with an exact count of reachable primes. |

The comparison to 4 concerns **permitted jumps**. Counting integer pairs with $0<u^2-uv+v^2\le k^2$ gives 60 moves for $k=4$ and 108 for $k=\sqrt{28}$. The improvement in length is $\sqrt{28}/4-1\approx32.3\%$. Comparing an exact radius at 4 to an upper bound at $\sqrt{28}$ would not establish a corresponding growth factor in the distance actually reached. No priority or record claim is made.

## Further reading

- Philip P. West, [*A Computational Exploration of Gaussian and Eisenstein Moats*](https://hdl.handle.net/10211.3/141937), master's thesis, California State University Channel Islands (2014). See also Philip P. West and Brian D. Sittinger, [*A Further Stroll into the Eisenstein Primes*](https://doi.org/10.4169/amer.math.monthly.124.7.609), *American Mathematical Monthly* **124** (2017), 609–620. These give the Eisenstein computational background.
- Narayana M. P. S. K. Bandara, [*Step-Norm Thresholds and Prime-Walk Connectivity in the Eisenstein Integers*](https://doi.org/10.5539/jmr.v18n3p101), *Journal of Mathematics Research* **18** (2026). Studies how the graph changes at represented norms and connectivity in disks through radius 200. Connectivity inside a finite disk alone cannot establish that a walk stops outside it.
- Ellen Gethner, Stan Wagon and Brian Wick, [*A Stroll Through the Gaussian Primes*](https://doi.org/10.2307/2589708), *American Mathematical Monthly* **105** (1998), 327–337. Classical computational background for the square lattice.
- OpenAI, [*Bounded-Step Walks on Gaussian Primes*](https://github.com/openai/math/blob/adc7f1241b42e322a6451854ab7e4b4c146bf78a/preprints/Bounded-Step-Walks-on-Gaussian-Primes-September-26-2026/paper.pdf), preprint (September 26, 2026), with [formalization notes](https://github.com/openai/math/blob/adc7f1241b42e322a6451854ab7e4b4c146bf78a/lean/docs/028.md). The Gaussian result concerns $\mathbb Z[i]$. The quadratic-field project credits this proof as its starting point and generalizes it to the setting used above.
