# Exact reconstruction from 17 points

Take a packing of 364 five-sets on 17 points. The
[four-deletion rank test](four-deletions.md) can be completed to a
necessary and sufficient extension test using two binary matrices.
The first determines candidate colourings of the 560 uncovered
quadruples. After a colouring is fixed, only the triples of internal
degree seven can still require choices.

**A reduction for the existence problem.** If a solution exists,
at least **105 of its 5,985** four-point deletions have at most
eight collisions, as defined below. For any of these deletions
the second matrix has full column rank. Thus in an existence test
one may restrict to packings with at most eight collisions. If the
first kernel also has dimension three, there is at most one extension
up to permuting the four new points.

More generally, for at least **1,575 deletions** each fixed colouring
has at most one completion, even allowing a rank deficiency in the
second matrix. These counts use the
[maximum of 84 Pasch configurations in an STS(19), Theorem 4.4 of Kaski and Östergård](https://aaltodoc.aalto.fi/server/api/core/bitstreams/cc849197-ff67-4d67-ba32-3dd34942d966/content#page=17).
The reconstruction itself is independent of that result.

## What the packing determines

Let $U$ be the 17 old points and $A$ the four new ones. Write $d(S)$
for the degree of $S$ in the packing, and call the uncovered quadruples
the leave. The following conditions are necessary.

* Each pair $e$ has degree 26 or 27. The pairs of degree 26, called
  deficient, form a 4-regular graph on 16 points with one isolated
  point $z$. In fact $A\cup\{z\}$ is a block. Each triple of $A$
  pairs its fourth point with $z$ and the remaining 16 points among
  themselves. These four matchings are disjoint and their edges are
  precisely the deficient pairs, by inclusion-exclusion.
* Every triple $T$ has degree 5, 6 or 7, so lies in $14-2d(T)$
  leave quadruples. The matching through $T$ contains $d(T)-5$
  pairs wholly in $A$. Call a triple of degree 7 **saturated**. Its two
  pairs form one of the three perfect matchings of $A$. It cannot
  contain a deficient pair $e$, since the three new points used with
  $e$ would include an edge of this matching.

For each old pair $e$, let $r_e$ be the number of saturated triples on
it. Their matchings on $A$ must be distinct, since a shared edge would
repeat a quadruple. In particular $r_e\le3$. Define the collision count

$$
 c(A)=\sum_{e\subset U,\ |e|=2}\binom{r_e}{2}.
$$

It counts pairs of saturated triples sharing two points. Both $c(A)$
and the set of saturated triples are known before choosing any new
blocks. The number of these triples is exactly the
[overlap sum](pair-overlap.md) $m(A)$, with average eight over $A$.

## First stage, colours of the leave

Label $A$ by $\mathbb F_2^2$. The colour of a leave quadruple is
the point of $A$ that completes it. Form the binary matrix $M$ with
columns the leave quadruples and rows indicating containment of
singletons, nondeficient pairs and degree-five triples. Every colour
occurs equally often in each row by the [rank test](four-deletions.md).
Consequently the two coordinate vectors $u,v$ of the colouring are
in $\ker M$, as is the all-ones vector $\mathbf 1$. These three
vectors are independent, since all four colours occur.

Try each three-dimensional subspace of $\ker M$ containing
$\mathbf 1$. Choose a basis $\mathbf 1,u,v$ and use the two bits
as colours. All choices of basis with that first element yield the
same colouring up to an affine permutation of the colours. Conversely
the affine group of the binary plane has $4\cdot6=24$ elements and
therefore includes every relabelling.

Require distinct colours on the leave quadruples through each triple.
Use these colours to add the blocks meeting $A$ once. If $d(T)=6$,
add $T$ together with the pair of missing colours. Also add
$A\cup\{z\}$.

## Second stage, matchings on the four colours

For each old pair $e$ cross off the edges of $A$ used with $e$ by the
degree-six triples. Reject a repeated edge.

* For a deficient $e$ the remaining edges must form a triangle. Add
  $e$ with the three points of the triangle. Require that the omitted
  colours at the four deficient pairs through each $x\ne z$ be distinct.
* For every other $e$ the remaining edges must be the union of
  $r_e$ perfect matchings. The three matchings partition the six edges,
  so the list is forced. Index the matchings by nonzero vectors $d$,
  the matching of index $d$ pairing $a$ with $a+d$ for each colour $a$.
  Write $L_e$ for the list of remaining indices.

Form the binary matrix $N$ of pairs versus saturated triples, recording
containment. For every saturated triple introduce a two-bit vector
$w_T$. Solve the linear equations

$$
 \sum_{T\supset e}w_T=\sum_{d\in L_e}d
$$

with **every** $w_T$ nonzero. The deficient rows can be dropped, as
they have no columns incident to them. With one term the equation
fixes it. With two terms the sum is nonzero and uniquely specifies the
unordered pair of distinct nonzero vectors. With three terms the sum
is zero, forcing all three values to be different. Thus each list is
used exactly once. Add $T$ with each of the two edges of its matching.

This proves sufficiency as well. The packing and the leave cover all
old quadruples. The tests at old triples handle quadruples with one
new point, and the edge lists handle those with two. The four omitted
colours at each old point other than $z$, together with the block
through $A$, handle those with three or four new points.

## How often the second stage is forced

Fix an old pair $e$ in a full design. Removing $e$ from the blocks
through it gives a Steiner triple system on 19 points. A collision
at $e$ comes from two more points $x,y$ such that the triples
$e\cup\{x\}$ and $e\cup\{y\}$ use different perfect matchings on
$A$. In the triple system the resulting four triples are a Pasch
configuration. Each of the six points occurs twice and any two
triples meet in one point.

Conversely a Pasch has three pairs of points occurring in no common
triple of the configuration. Any one can play the role of $x,y$, with
the remaining four points forming $A$. Thus each Pasch contributes
exactly three collisions over all deletions. The cited bound gives

$$
 \sum_A c(A)\le3\binom{21}2\cdot84=52920.
$$

Suppose $N$ has a nonzero binary kernel vector. In the corresponding
nonempty collection of saturated triples, each used pair occurs twice
since $r_e\le3$. The collection has even size and each triple has
three distinct neighbours sharing pairs with it. With four triples
every two would be neighbours, requiring four distinct matchings of
$A$. Therefore there are at least six triples and at least nine
collisions. At least $5985-52920/9=105$ choices of $A$ have
$c(A)\le8$, proving the rank claim.

For the uniqueness bound, compare two distinct completions of the
same colouring. Take the $f$ saturated triples where the matchings
change, on $v$ points. At each pair, the changed triples use the
same set of colours in the two assignments. Thus each used pair
is in at least two changed triples.

At any of the $v$ points remove that point from the changed triples
through it. The resulting simple graph, ignoring isolated vertices,
has minimum degree at least two. It cannot be a triangle. Its three
edges would have three distinct matching indices, and the sets of
indices at the two ends of each edge would force that edge's index
in both assignments. There are therefore at least four edges, so
$3f\ge4v$.

If $f\le7$ then $v\le5$. On five points at most two triples can use
the same matching index, since their complementary pairs must be
disjoint. Hence $f\le6$ and $v\le4$. On four points at most one
triple can use each index, giving $f\le3$ and $v\le2$, impossible.
Thus $f\ge8$, with at least $3f/2\ge12$ collisions. This leaves at
least $5985-52920/12=1575$ choices with uniqueness for a fixed colouring.

## Reproduction

Run [the checker](../scripts/four_extension.py) from the project root.

~~~sh
python3 scripts/four_extension.py
python3 scripts/four_extension.py packing.json
~~~

With a file, use a JSON array of 364 five-element arrays of distinct
integers from 0 to 16. The checker verifies all 5,985 quadruples before
printing an extension. It handles arbitrary collision counts. Both
stages can take exponential time if there are many free variables.

Without a file it rejects the [zero-sum packing](four-deletions.md)
and checks the [same two examples](three-deletions.md#verification-and-use)
as the three-deletion test. It checks every deletion up to the
generating affine action. For order $n$ it replaces 27 by
$(n-2)(n-3)/6-4(n-3)/2+6$ and 5 by $(n-3)/2-4$ in the pair and
triple thresholds. The recovered systems include the original in each
case, up to permuting the four deleted points.

| Order | Deletion orbits | Leave size | Nullity of $M$ | Nullity of $N$ | Extensions per orbit representative |
|---|---:|---:|---:|---:|---:|
| 11 | 6 | 20 | 6 | 0 | 2 |
| 23 | 35 | 816 | 3 | 0 | 1 |
