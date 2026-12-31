# How far can you walk on Eisenstein primes?

**With jumps of length at most $\sqrt{28}\approx 5.292$, every walk from 0 stays strictly within radius 8,000,000,157.** The same radius works for every jump limit below $\sqrt{31}$. This repository gives a computer-assisted proof, the full search logs, and code to reproduce the bound.

**Is there a largest moat?** No. A [general theorem for quadratic fields](LITERATURE.md#why-there-is-no-largest-moat) implies that every fixed finite jump limit traps the walk in a finite component. The contribution here is an explicit location for a barrier at $\sqrt{28}$.

[Illustrated proof (PDF)](sqrt28/output/pdf/eisenstein-moat-28.pdf) · [Proof and arithmetic](sqrt28/README.md) · [Literature and attribution](LITERATURE.md) · [Full log](sqrt28/result28.txt)

## What changes beyond 4?

Write $\omega=(-1+i\sqrt{3})/2$. Start at 0 and step on primes in $\mathbb Z[\omega]$. A jump by $u+v\omega$ has squared length $u^2-uv+v^2$. A **$k$-moat** blocks escape even when jumps of length exactly $k$ are allowed.

| Jump limit | Nonzero lattice moves | What the calculation establishes |
|---|---:|---|
| $4$ | 60 | [Galimov, v2.0](https://doi.org/10.5281/zenodo.25820153) reports the exact component and a farthest distance of about 220,564.395. |
| $\sqrt{28}$ | 108 | The [strip search](sqrt28/sections28.cpp) rules out escape and gives an upper bound on distance. |
| $\sqrt{31}$ | 120 | The [probes](sqrt28/sample31.txt) cover only parts of several strips. No explicit barrier at this jump length is claimed here. |

Going from 4 to $\sqrt{28}$ permits **32.3% longer jumps and 80% more displacement vectors**. The method avoids enumerating the entire component of 0. It asks whether any walk could cross a particular strip, even if it could start at any candidate entry point. This proves an upper bound without determining the exact component size or its farthest prime.

The gap between $\sqrt{28}$ and $\sqrt{31}$ is arithmetic. An Eisenstein norm is 0 or 1 modulo 3, excluding 29. An even norm is divisible by 4, excluding 30. The vector $(6,1)$ has norm 31.

## Why the barrier works

1. **Fold the plane.** Rotations and reflections send all points into a 30° sector without increasing any jump or changing any distance from 0.
2. **Cover every entry.** In the folded sector a walk going far enough must cross a strip of 12,288 rows beginning at $a=8{,}000{,}000{,}000$. Each jump changes the row by at most six. Search all possible entries in the first six rows, using 61,036 overlapping sections with guards at their artificial sides.
3. **Allow extra paths.** The sieve and Fermat test retain every prime. Even a composite that passes can only add possible paths. No assumption about the frequency of pseudoprimes enters the proof.

![Maximum row reached in consecutive groups of 256 sections. The peak is 3,259 and the first possible exit row is 12,282.](sqrt28/rows.svg)

All sections passed. The highest row reached was **3,259**, fully **9,023 rows** short of the first possible exit row. This gives the initial radius bound 8,000,003,259. Only the section touching the real axis can reach modulus 8,000,000,000. [Checking its distances](sqrt28/README.md#sharpening-the-radius) gives the sharper result

$$
|z|^2\le 64{,}000{,}002{,}496{,}000{,}026{,}523 < 8{,}000{,}000{,}157^2.
$$

## Reproduce the result

**Check the saved evidence** with Python 3.8 or newer, from the repository root.

```sh
cd sqrt28
python3 check.py
```

This checks coverage, counts, extrema and agreement with the saved reference results. The full run logged **24,147,101,151 candidate visits** and **93,262,282,605 Fermat tests**. Visits include overlap between sections and may include composites.

**Recompute the independent sample** on 64-bit Linux with GCC, from the same `sqrt28` directory.

```sh
g++ -O3 -std=c++17 reference28.cpp -o reference28
python3 check.py --reference ./reference28
```

This repeats 12 sections with a second algorithm, including both ends and the section reaching row 3,259. It also repeats the radial calculation for section 0. For a fresh search of **all 61,036 sections**, follow the [full reproduction instructions](sqrt28/README.md#reproduce). A log check or a sample alone cannot establish that the entire search ran correctly.

[Earlier calculations](earlier/README.md) cover squared jump limits 19, 21, 25 and 27. The [standalone exact sieve for 19](earlier/eisen19.cpp) is a smaller demonstration that 4 can be exceeded.
