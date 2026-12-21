# A parity test for cyclic actions of orders two and four

**Order four.** The star at the fixed point must pass a binary test
involving just its 60 free orbits of quadruples. The test distinguishes
two valid stars differing only on eight points. On any two cycles
where the switch described below is possible, **at most one** of the
two choices can extend with the prescribed symmetry.

**Order two with one fixed point.** There is a related parity equation
linking the star and the ten triple systems derived at swapped pairs.

In both cases this gives the **only** extra obstruction to solving the
transversal coverage equations modulo two once the triple counts
balance. The [signed version](signed-transversals.md) adds one more
test to allow integer coefficients of either sign. The exact cover
with nonnegative coefficients remains open.

## Decomposing the blocks

An involution $s$ with one fixed point $p$ exchanges the two points
of each of ten pairs $P_i$. The union of any two pairs is invariant,
so its completion must be $p$. As in the
[ten-pair construction](paired.md), a *transversal* set avoids $p$
and takes at most one point of each pair. The remaining blocks fall
into three families.

* The star at $p$ has 240 transversal quadruples $A$ in addition to
  the 45 pair unions. Each transversal triple lies in exactly one
  member of $A$.
* For each $i$, the blocks containing $P_i$ away from $p$ consist of
  $P_i$ and a transversal triple from the other nine pairs. Write
  $T_i$ for these triples. Each transversal two-set on the nine pairs
  lies in exactly one member of $T_i$. There are 48 such triples,
  giving 24 orbits under $s$.
* All remaining blocks are transversal five-sets.

Let $D_i$ consist of the quadruples obtained by adjoining either
point of $P_i$ to a member of $T_i$. The transversal quadruples
still to cover are precisely those outside $A$ and all $D_i$.
For necessary conditions we assume no conflicts in these given
families.

## The binary problem

Take $G=\langle s\rangle$ or $G=\langle g\rangle$ with $g^2=s$.
In the latter case the [fixed point bound](dihedral.md#fixed-points)
forces $s$ to fix one point, because $21-3$ is not divisible by four.
Thus $g$ fixes $p$ and acts on five cycles of length four.

Over $\mathbb F_2$ let $C_k$ have one basis element per $G$-orbit
of transversal $k$-sets. Map each set to the sum of its faces in
$C_{k-1}$, writing $\partial_k$ for this map. All nonempty transversal
sets have trivial stabilizer since $s$ preserves none of them.
Accordingly a column counts the appearances of any representative
of a face orbit in the full orbit of the larger set. Also
$\partial_{k-1}\partial_k=0$, since each smaller face occurs twice.

Write $L\in C_4$ for the remaining quadruple orbits. Then
$\partial_4 L=0$. Each transversal triple lies in 14 transversal
quadruples, one from $A$. Each $D_i$ contributes one if the triple
meets $P_i$ and zero or two otherwise. Three pairs meet the triple,
so the remaining count is even. This argument counts actual sets,
hence works for both groups even when $G$ permutes the $D_i$.

We need $L=\partial_5 X$. For this binary relaxation we allow **all**
transversal five-set orbits as variables, including those containing
quadruples already covered. The checker gives

| Group order | $\dim C_3$ | $\dim C_4$ | $\dim C_5$ | Rank of $\partial_4$ | Rank of $\partial_5$ | Rank of $\partial_4$ with test row |
|---:|---:|---:|---:|---:|---:|---:|
| 2 | 480 | 1,680 | 4,032 | 399 | 1,280 | 400 |
| 4 | 240 | 840 | 2,016 | 199 | 640 | 200 |

In each case $\ker\partial_4/\operatorname{im}\partial_5$ has
dimension one. The test row below vanishes on the image and increases
the first rank by one. Thus its value on $L$ must be zero and this
suffices for the stated relaxation.

## The order-two test

Index the pairs from 0 to 9 and give their two points bits 0 and 1.
For a transversal set read its bits in increasing order of pair
index. Write $a(B)$ for the indicator that consecutive bits differ.
It is constant on an orbit under $s$. For an invariant family, write
$a(\mathcal B)$ for the sum modulo two over its **orbits**.

Then
$$
                 a(A)=\sum_i a(T_i)\pmod 2.
$$

Indeed $a$ on quadruples sums to zero over the faces of a five-set.
It is the product of successive bit differences modulo two. In the
face sum, deleting an interior bit replaces two consecutive differences
by their sum, so each product omitting one difference occurs twice.
All quadruples together give $\binom{10}4=210$ alternating orbits.

It remains to show $a(D_i)=a(T_i)$. For a triple on three other pairs
sum the alternating test over the two choices of bit at $i$.
The result is the alternating test on the triple plus a correction.
The correction is the number modulo two of its two-subsets with
different bits that lie wholly before or wholly after $i$. To see
this, insertion at an end contributes just the triple test. If
inserted internally, it requires the two surrounding bits to be equal
instead of different, contributing the extra difference at the
other end. The correction formula gives both cases because the three
differences of a triple sum to zero. Over $T_i$ each other pair of
indices supplies one two-set orbit with different bits. The total
correction is $\binom i2+\binom{9-i}2=36-i(9-i)$, even.

## The order-four test

Number the cycles from 0 to 4. In each cycle use positions
$0,1,2,3$ with $g$ advancing by one. Opposite points form a pair.
Order a transversal set by cycle and, for two points in one cycle,
put the one followed immediately by the other first. This order
survives deletion and application of $g$.

Let $d(a,b)$ be the representative of $b-a$ modulo four in
$\{0,1,2,3\}$ and define
$$
 c(a,b,e)=\mathbf1_{d(a,b)+d(b,e)\ge4}.
$$
For the ordered positions $a,b,e,f$ of a quadruple take the weight
$$
             w(a,b,e,f)=(d(a,b)\bmod 2)\,c(b,e,f).
$$
**Sum this weight on the 60 orbits of $A$ under $g$. The result
must be even.**

For the proof put $u(a,b,e)=(a\bmod 2)c(a,b,e)$. This helper is
invariant under $s$. On any quadruple the sum of $u$ on its faces
equals $w$ modulo two. Indeed the four carry terms on the faces
sum to zero modulo two, since
$4c(a,b,e)=d(a,b)+d(b,e)-d(a,e)$.
It follows by double counting faces that $w$ sums to zero on the
boundary of a five-set. The weight itself is invariant under $g$.

The total weight of all 840 quadruple orbits is 170 by enumeration.
For each cycle $i$ let $P$ be its pair at positions 0 and 2. The
two families from the opposite pairs of this cycle are exchanged by
$g$. Each orbit in their union therefore has exactly one $s$-orbit
in $D_P$. Its weight sum over these representatives is the sum of
$u$ on the boundary of $D_P$ modulo two. This boundary, now taken
under $s$, consists of the transversal triples meeting $P$, by the
earlier incidence count. Enumerating these triple orbits gives sums
$4,16,22,22,16$ for cycles 0 through 4 respectively. All are even.
Only the weight of $A$ remains in the equation for $L$.

### A switch that changes the answer

Take two cycles, hence four opposite pairs. If $A$ includes one of
the two parity classes of the 16 words taking a point of every pair,
it contains eight such quadruples on those cycles. Interchanging
the two classes preserves triple coverage, because either choice
uses every transversal triple on the four pairs once. It also
preserves the cyclic action. Use bit zero for positions 0 and 1,
bit one for positions 2 and 3. Advancing all positions flips two
of the four bits, after reordering the pairs.

The 16 words give four orbits. Write their positions in order as
$(0,1,t,t+1)$ after rotation, with addition modulo four.
Exactly one of the four choices has weight one, when $t=0$.
The switch therefore reverses the test bit. This applies independently
on every such pair of cycles, so at most half the labelled stars in
any nontrivial family of these switches can extend with this action.

## Verification

Run [antipodal.py](../scripts/antipodal.py) with
`python3 scripts/antipodal.py`. It enumerates orbits and checks the
weights, ranks and correction formula using integer bit operations.
It also constructs an example containing a switch on the first two
cycles. To find the example only, it simultaneously exchanges cycles
0 and 1 and cycles 2 and 3. It covers the remaining triple orbits one
at a time using quadruple orbits. After switching, it expands both
stars and checks all 1,140 triples individually. The two weight totals
are **14 and 13**. The second star cannot extend with this order-four
action. The first passes the star parity test.
