# Bounding seven-set counts by overlapping nine-sets

Let $t$ count the seven-sets containing three blocks in any $S(4,5,21)$.
Then

$$
 t\le 9526.
$$

Consequently **at least 19,302** seven-sets contain exactly two blocks,
and **at least 10,994** contain none. Some derived quadruple system has
at most **453** triangles in its [pair graph](pair-graph.md). These
improve the [four-block bounds](four-blocks.md) without using any
assumption about automorphisms.

The proof uses integer inequalities on small packings. The first
inequality, on just 32 patterns, gives $t\le10066$. The second checks
how these patterns fit together on nine points. Both can be verified
with the same [standalone program](../scripts/nine_sets.cpp).

~~~sh
c++ -std=c++20 -O3 scripts/nine_sets.cpp -o /tmp/check-nine
/tmp/check-nine
~~~

## Statistics on eight points

On an eight-set $W$, complement each internal block in $W$ to get a
triple. The resulting family $H$ has no repeated pair. Indeed two
triples sharing a pair would have complementary blocks sharing four
points. Say two triples meet if they have a common point.

Use the following ten statistics $s(H)$ in the order shown. A star is
a selection of three triples sharing a point. The final two rows count
a star together with a fourth triple meeting the indicated number of
its members. Every selection is unordered apart from this distinction.

| Statistic | Sum over all $W$ |
|---|---:|
| Constant one | $203490$ |
| Triples | $670320$ |
| Disjoint pairs of triples | $191520$ |
| Meeting pairs of triples | $670320$ |
| Three triples with one meeting pair | $47880-3t$ |
| Three triples with two meeting pairs | $287280-6t$ |
| Three pairwise meeting triples without a common point | $191520$ |
| Stars | $14t$ |
| Star with a fourth triple meeting two members | $12t$ |
| Star with a fourth triple meeting three members | $8t$ |

Here is a derivation of the table.

* There are $\binom{21}8$ choices of $W$. Every block lies in
  $\binom{16}3$ of them. A pair of blocks meeting in two points uses
  eight points, and a pair meeting in three uses seven. The respective
  numbers of pairs are $1197\cdot320/2$ and $1197\cdot80/2$ by the
  [pair counts](moments.md). The latter pairs each occur on 14
  eight-sets and give the meeting pairs of triples.
* In a seven-set, the pairs complementary to the blocks are disjoint.
  Thus each pair of blocks $F\cup P,F\cup Q$, with $|F|=3$ and
  $|P|=|Q|=2$, either lies in a three-block seven-set or has the
  completion of $P\cup Q$ outside its union. There are $3t$ pairs of
  the first kind. For the other $47880-3t$, adjoining the completion
  gives exactly the desired three triples with one meeting pair.
  Indeed the third triple must avoid both $P\cup\{x\}$ and
  $Q\cup\{x\}$, so must be $F$, where $x$ is the added point.
* For two meeting pairs, start with the same two blocks and seek a
  third block meeting the first in two points and the second in three.
  It must consist of $Q$, one point of $P$, one of $F$, and a new
  point. Of the six choices for the first four points, all have
  external completions except when $P\cup Q$ completes inside $F$.
  In that case the two choices using this completion in $F$ fail.
  One may exchange the roles of the original blocks, and every result
  is obtained from either meeting pair. Thus the count is
  $6\cdot47880-2\cdot3t$.
* Take a five-set $X$ that is not a block. Its five quadruples have
  distinct completions outside $X$. Repeated completions would give
  two blocks sharing four points. Choose three of these five
  completions and adjoin them to $X$. The complements of the three
  corresponding blocks are pairwise meeting triples with no common
  point. Conversely their three pairwise intersections give precisely
  the added points. This accounts for
  $(\binom{21}5-1197)\binom53=191520$ selections.
* A star comes from a three-block seven-set and any of 14 new points.
  In that seven-set the three complementary pairs leave one point over.
  A fourth triple must avoid the centre of the star and contain at
  most one point of each pair. The possibilities are the leftover
  point and a choice from two pairs, or a choice from each pair. There
  are 12 and 8 choices respectively. Each works with exactly one new
  point, since the four remaining old points require a completion
  outside the seven-set. No fourth triple can pass through the centre
  because the other three already use six of the other seven points.

## First certificate

Take the dot product of $s(H)$ with

$$
 (560,-316,72,156,88,4,-57,-80,-19,19).
$$

It is nonnegative on every partial triple system on eight points.
The checker verifies this on 32 representatives. To check that the
list suffices, it forms every relabelling of each representative and
checks closure under adjoining any legal triple to any representative.
The empty family is present, so induction gives all families. There
are 231,577 labelled ones.

Summing the dot products using the table gives
$14938560-1484t\ge0$, proving the first bound.

## Transferring weights between eight-sets and nine-sets

For an eight-set $W$ call a four-set $P\subset W$ eligible if it contains
no triple of $H$. Equivalently, $W\setminus P$ has no internal completion.
Let $c(H,P)$ be any weight invariant under simultaneous relabelling.
Fix the vector

$$
 w=(42131,11569,-90923,22308,89807,151970,174611,-440806,-124117,-144759).
$$

For a nine-set $V$ and $z\in V$, take $W=V\setminus\{z\}$. Define

$$
 L(V,z)=w\cdot s(H)
 -\sum_{P\text{ eligible}} c(H,P)
 +13\sum_{\substack{P\text{ eligible}\\
 (W\setminus P)\cup\{z\}\text{ a block}}} c(H,P).
$$

The key is that each $W$ occurs 13 times. For each eligible $P$
exactly one of those 13 points completes $W\setminus P$ to a block.
The two weight terms thus cancel in the global sum. Locally they let
us prove a stronger inequality.

The program supplies 388 integer weights, one per orbit of eligible
four-sets under each representative's permutations preserving its
triples. Points are bits 0 through 7 in a mask. Within each representative
the weights are ordered by the smallest mask of the orbit. An arbitrary
relabelling to the representative gives the same weight because the
weights are constant on these orbits.

## Checking the local inequality

For every packing on nine points, the checker proves
$\sum_{z\in V}L(V,z)\ge0$. Complement its blocks in $V$ to give
four-sets with no repeated triple. The four-sets through $z$ with $z$
removed give exactly $H$. Those avoiding $z$ give exactly the terms
of the last sum.

Choose a point of maximum degree in this family of four-sets, label it
8, and use each of the 32 representatives in turn for its link. All
other four-sets must be eligible for this representative. Adjoin them
in increasing mask order, allowing no repeated triple or degree above
that of 8. Every prefix is tested. This covers all cases up to
relabelling, with repetitions harmless. There are 939,168 visits and
the smallest score is 3.

The coefficients were found by linear programming and rounding. The
verification uses only the listed integers. After cancellation the
inequality reads

$$
 0\le \sum_{V,z} L(V,z)
 =13(95267494350-10000001t).
$$

The bound follows by integrality. The two other seven-set counts are
$47880-3t$ and $20520-t$ by the first two moments. The 21 triangle
counts in the pair graphs sum to $t$.

## A local consequence for a possible construction

Choose a block $B$ and a point $x$ outside it. Each of the ten triples
of $B$ pairs $x$ with one of the other 15 outside points. For at least
**100** choices of $(B,x)$ these ten partners include at least eight
distinct points.

Indeed, two triples giving the same partner must intersect in just one
point. Their complementary pairs in $B$ are disjoint, so no partner
occurs three times. Each repeated partner gives a three-block seven-set
containing $B$ and $x$, and conversely. Over $1197\cdot16=19152$
choices there are $6t$ repetitions, since each such seven-set supplies
three choices of $B$ and two of $x$. If $k$ choices have at most two
repetitions, then $3(19152-k)\le6t\le57156$, giving $k\ge100$.
