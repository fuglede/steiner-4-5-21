# Symmetries after deleting two, three or four points

Take **any** induced packing in a hypothetical $S(4,5,21)$, retaining
only blocks contained in the surviving point set $U$. Its automorphisms
need only preserve the packing. In particular we allow permutations
that fail to extend to the full design.

| Size of $U$ | Order of the packing's automorphism group | Fixed points of a nonidentity element |
|---|---|---|
| 19 | divides 8 | one or three |
| [18](terminal-triples.md) | $1,2,3,4,6,8,9,18$ | zero or two |
| [17](restriction17.md) | divides 16 | one, three, five or seven |

In the second row, all elements of order three are fixed-point-free.
No row requires a unique extension. The [four-deletion proof](restriction17.md)
uses a separate group enumeration.

Write $b(Y)$ for the number of blocks contained in $Y$. We use two
elementary bounds.

* For $|Y|=6,7,8,9,10$ the respective upper bounds are
  $1,3,8,18,36$. For seven points take complementary disjoint pairs.
  On eight points the complements form triples with no repeated pair,
  so point degrees are at most three. On nine points the complements
  are quadruples with no repeated triple, so the quadruples through
  each point give at most eight triples on the other eight points.
  On ten points a pair has degree at most eight by the same triple
  bound. Summing through a point gives point degree at most 18, hence
  at most 36 blocks.
* By inclusion-exclusion, for $|Y|=m$,
  $$b(Y)+b(Y^c)=1197-285m+57\binom m2-9\binom m3+\binom m4.$$

Let $F$ denote the deleted points and let $Y$ be the fixed set in $U$
of a packing automorphism. Write $f=|Y|$. Every quadruple in $Y$ is
either covered in $Y$ or completed by a point of $F$. Indeed the unique
internal completion, if any, is fixed. Counting blocks inside $Y$ and
the blocks on four points of $Y$ with one of $F$ gives the lower bound

$$
 b(Y\cup F)\ \ge\ b(Y)+\binom f4-5b(Y)=\binom f4-4b(Y).
 \tag{1}
$$

## Nineteen surviving points

Write $F=\{a,b\}$. A triple in $U$ has internal degree seven or eight,
with degree eight exactly when it forms a block with $F$. These
exceptional triples form a Steiner triple system on $U$, since each
pair completes with $F$ in exactly one way. The packing determines this
triple system.

Its fixed points are closed under pair completion. A proper fixed set
has size at most nine. Indeed a nonfixed point pairs every fixed point
with a different nonfixed point in this triple system. If $f\ge2$,
the triple system on the fixed set forces $f$ odd and $f(f-1)$
divisible by six. This leaves $3,7,9$.

At $f=7$ or 9 we can add the $f(f-1)/6$ blocks on $F$ and a fixed
triple to (1). The resulting lower bounds are 30 and 66, respectively.
They exceed the corresponding upper bounds 18 and 42 for nine and
eleven points. Thus $f\le3$.

### Every odd prime is excluded

The leave quadruples through each triple number either zero or two,
since the internal degree is eight or seven. Join the two when they
occur. The graph on leave quadruples is bipartite, coloured by their
completing points $a,b$.

Every proper two-colouring gives an extension. Use the indicated
completion on each leave quadruple, and take the exceptional triples
together with $F$. The triples with two leave quadruples see both
colours exactly once. At the other triples both new points occur
together. Quadruples with both new points are covered by the triple
system.

There are $2^c$ labelled colourings for $c$ connected components. A
permutation of odd prime order $p$ preserving the packing therefore
fixes at least one colouring and extends with $a,b$ fixed, in the
design from that colouring.
Since $f\in\{0,1,3\}$ and $p$ divides $19-f$, there are only two
possibilities.

* If $f=1$, then $p=3$. The full action fixes three points. A
  three-cycle together with any fixed point must be completed by
  another fixed point. This would pair off three points.
* If $f=0$, then $p=19$. The [published order bound](https://doi.org/10.1002/jcd.21370)
  excludes this case. An independent short check is given below.

Hence the group is a 2-group, by Cauchy's theorem. In particular every
nonidentity element fixes one or three old points.

### Passing to eighteen points

There is a common fixed point because the group is a 2-group acting on
19 points. Deleting this point embeds the group into the automorphism
group on the remaining 18 points. This group has order dividing 72 by
the [three-deletion bound](restriction18.md), whose proof uses only
the eighteen-point part of this note. Therefore the original order
divides **eight**.

### A direct bound of 16 without enumerating regular actions

There is a common fixed point because 19 is odd. If there are three
or more, choose a fixed triple of the triple system. If only one, some
orbit has size two since $18\equiv2\pmod4$. Its two points complete to
a common fixed point in the triple system. Thus there is always a
setwise invariant triple $T$ of the triple system. Its pointwise
stabilizer $H$ has index at most two and acts freely on the other
16 points.

Suppose $|H|=16$. An involution in $H$ fixes exactly $T$. For any
of its transpositions $P$, the third point of the triple system on
$P$ is a fixed point $x\in T$. The triple $P\cup\{x\}$ therefore has
no leave quadruple through it. Adjoining another point of $T$ gives
a fixed quadruple completed internally by the remaining point of $T$.
Hence $T\cup P$ is a block. All transpositions are now determined by
the matching at $T$ in the packing, so $H$ has just one involution.

On the other hand, the three points in $T$ give three distinct
$H$-invariant perfect matchings on the 16 points, by taking the
triples of the triple system through those points other than $T$.
In a regular action, an invariant matching is determined by the
partner of the identity. Left translation by that partner interchanges
the endpoints of the pair, so the partner is an involution. This
contradiction proves $|H|\le8$, giving the bound.

## Eighteen surviving points

Use the [three-deletion notation](three-deletions.md). The packing
determines a perfect matching $M$. A terminal triple has just one
leave quadruple and is completed to a block by two points of $F$.
Each pair outside $M$ is in three terminal triples. No pair in $M$
is in one.

It suffices first to treat an automorphism of prime order $p$.
The fixed set $Y$ is a union of matched pairs, so $f$ is even. Each
of those pairs gives a block with $F$. Also, when $p\ne3$, every
fixed pair outside $M$ belongs to at least one fixed terminal triple,
by the action on its three terminal triples. Thus (1) improves to

$$
 b(Y\cup F)\ge\binom f4-4b(Y)+\frac f2+
 \mathbf1_{p\ne3}
 \left\lceil\frac{\binom f2-f/2}{3}\right\rceil .
$$

Indeed the indicated triples contribute distinct blocks with two
points of $F$. For $f=8,10$ we have $p\ne3$ since $p$ divides $18-f$.
For larger $f$ we can drop the final term. The elementary bounds
above give the following contradictions.

| $f$ | Upper bound on $b(Y)$ | Lower bound on $b(Y\cup F)$ | Upper bound on $b(Y\cup F)$ |
|---|---:|---:|---:|
| 8 | 8 | 50 | 42 |
| 10 | 36 | 85 | 79 |
| 12 | 54 | 285 | 177 |
| 14 | 119 | 532 | 364 |
| 16 | 257 | 800 | 684 |

If $f=4$, every fixed triple contains a matched pair. No fixed
terminal triple is possible, already a contradiction since $p$ divides
14.

If $f=6$ and $p=2$, all 12 unmatched pairs in $Y$ must be in fixed
terminal triples. Every such triple is in an internal block of $Y$,
since among the three ways to add a fourth point in $Y$ at most one
is a leave quadruple. The other completions stay in $Y$ by fixedness.
One block covers at most ten pairs, and $b(Y)\le1$.

Finally let $f=6$ and $p=3$. If $Y$ contains a block, choose a triple
in it containing a matched pair. Of the three quadruples in $Y$
through this triple exactly one is in the leave. But the triple is
nonterminal, so there are three leave quadruples through it in $U$.
The other two could neither move under an element of order three nor
be fixed outside $Y$. Thus every quadruple in $Y$ is a leave quadruple.
Colour the edges of the complete graph on $Y$ by the completing
points in $F$ of their complementary quadruples. Intersecting edges
need different colours, since their complements share a triple.
Five edges meet at a vertex and there are only three colours.

This proves $f\le2$. For any nonidentity element, taking a power of
prime order can only enlarge the fixed set. Every stabilizer of an
ordered pair outside $M$ is therefore trivial, since the partners of
both fixed points would also be fixed. The group order divides the
number $18\cdot16=288$ of such ordered pairs. In particular an element
of order three fixes no points, since its fixed set size is divisible
by three. The [matched-pair argument](restriction18.md) excludes a
subgroup of order 16, improving the divisibility bound to 72.
The [terminal triple argument](terminal-triples.md) excludes orders
12, 24, 36 and 72, and leaves only regular abelian groups at order 18.

## Independent order-19 check

Run [the checker](../scripts/restriction_groups.py) with
~~~sh
python3 scripts/restriction_groups.py
~~~

For an order-19 extension on the 19 moving points and two fixed points
$a,b$, put the moving labels in $\mathbb Z/19$ with the generator
adding one. All subsets of sizes two through five on these labels
have 19 translates. The checker uses three successive exact covers.

1. Choose triple orbits covering all pair orbits, to use with both
   fixed points. There are 32 choices. Normalize by multiplication
   by a nonzero residue.
2. Choose quadruple orbits covering the remaining triple orbits,
   to use with $a$. The same list works for $b$. Try every unordered
   pair of disjoint choices.
3. Choose five-set orbits covering the quadruple orbits left over.

At each stage a candidate orbit must have distinct orbits for the
one-point deletions of its representative. Otherwise translation would
give repeated coverage. The recursion chooses an uncovered orbit and
tries every candidate covering it without overlap.

| Multiplicity of the triple system under multiplication | Choices for one fixed point | Disjoint pairs | Completions |
|---:|---:|---:|---:|
| 2 | 1 | 0 | 0 |
| 6 | 6 | 6 | 0 |
| 6 | 12 | 30 | 0 |
| 18 | 10 | 20 | 0 |
