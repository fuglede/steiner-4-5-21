# A parity test for the 21 derived systems

Order the points of a Steiner quadruple system $Q$ on 20 points.
For each block, list its four triples in lexicographic order.
Concatenate these lists in any order of the blocks. All 1,140 triples
occur once. Write $\epsilon(Q)$ for the sign of this permutation
relative to the lexicographic list of all triples.

This is an isomorphism invariant. Interchanging two blocks moves four
entries past four others. Swapping two adjacent point labels acts on
the full list of triples by $\binom{18}2=153$ transpositions. Within
the individual blocks it reverses the order of two triples for each of
the nine blocks containing both points. These changes cancel in sign.

**Theorem.** In an $S(4,5,21)$ an even number of the 21 stars $Q_x$
have sign $-1$. Here $Q_x$ is the quadruple system obtained by deleting
$x$ from all blocks containing it. In particular at least one star has
positive sign. Both signs occur for quadruple systems of order 20
considered in isolation.

If a group of order a power of two acts on the design, every orbit
other than a fixed point has even size. The parity condition therefore
holds on the fixed points alone. In particular the unique fixed point
of any such action with just one fixed point must have positive sign.

## A sign for each triple

In a putative design, the blocks containing a triple $F$ pair the other
18 points. Order each pair increasingly, concatenate the pairs in any
order, and let $s(F)$ be the sign of the resulting list relative to
the natural order of those 18 points.

The three identities below use the same point ordering throughout.

$$
 \prod_{F\supset e}s(F)=+1\quad\text{for each pair }e,
 \qquad \prod_{F\ni x}s(F)=\epsilon(Q_x),
 \qquad \prod_F s(F)=+1.
$$

Multiplying the middle identities counts each triple three times, so
the last identity proves the theorem.

## Proof by ordering flags

In an $S(t,t+1,n)$, a flag is a pair $F\subset D$ of sizes $t-1,t$.
Let $a(n,t)$ be the parity bit for changing from the lexicographic
order on $(F,D)$ to that on $(D,F)$. Let $b=\binom nt/(t+1)$.
Also let $z$ be the parity bit of the list of all $D$ grouped by
their unique block, with lexicographic order inside each block.
For even $t$ we may fix an arbitrary block order, as $z$ will
disappear from the formula.

Compute the parity of the same change of order by taking a detour.

1. For each $F$ group the $D$ by their completing block, keeping
   each pair in order. This contributes the sum of the parity bits
   of the matchings at all $F$.
2. Regroup the flags by block, then by $F$, then by $D$. This
   permutes whole pairs and costs zero.
3. Within each block change to order $(D,F)$. This costs $b\,a(t+1,t)$.
4. Sort the groups for $D$ into the global order. Each group has
   $t$ flags, so this costs $t^2z$.

The sum of the matching parities is consequently
$a(n,t)+b\,a(t+1,t)+tz$ modulo two. For our three applications we get

| System | $t$ | $n$ | $b$ | $a(n,t)$ | $a(t+1,t)$ | Sum modulo two |
|---|---:|---:|---:|---:|---:|---:|
| Derived at a pair | 2 | 19 | 57 | 0 | 0 | 0 |
| Derived at a point | 3 | 20 | 285 | 1 | 1 | $z$ |
| Full system | 4 | 21 | 1,197 | 1 | 1 | 0 |

In each case the matchings are precisely the original triple matchings
containing the points of derivation. This proves all three identities.

The entries can be calculated from
$$
 a(n,t)=a(n-1,t)+a(n-1,t-1)
       +(n-1)\binom{\binom{n-1}{t-1}}2\pmod 2,
$$
with zero for $t=0$ or $t>n$. Separate flags according to whether the
first point lies in $F$, in $D\setminus F$, or outside $D$. The first
and last classes give the two smaller permutations. In the middle
class the two orders agree. There are $m=\binom{n-1}{t-1}$ middle flags.
In the initial order the last class contributes $n-t$ flags after
each middle flag with the same $F$. In the final order the first
class contributes $t-1$ flags before each middle flag with the same
$D$. This gives $(n-t+t-1)\binom m2$ crossings between classes.

## Independent examples

Run [star_signs.py](../scripts/star_signs.py) with
`python3 scripts/star_signs.py`. It checks the table by direct sorting
and by the recurrence. To produce examples of both signs, it generates
a dihedral action on four five-cycles. The rotation advances them all
and the reflection negates the positions and exchanges the last two
cycles. The script covers 123 triple orbits using the 370 quadruple
orbits without internal conflicts. Its first and seventh solutions
have opposite signs. It verifies all triples individually and checks
the signs both by the triple order and by the pair matchings.
