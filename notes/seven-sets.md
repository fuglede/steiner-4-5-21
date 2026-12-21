# Seven-sets with exactly two blocks are compulsory

In any solution there are at least **1,602** seven-sets containing
exactly two blocks, and at most **15,426** containing three blocks.
No symmetry is assumed. The [four-block certificate](four-blocks.md)
strengthens these bounds to 13,857 and 11,341 respectively.
The [nine-set argument](nine-sets.md) gives 19,302 and 9,526.

Write $D,t$ for those two numbers. The [pair count](moments.md) on
seven-sets gives $D+3t=47880$. The key is to compare the derived
quadruple systems at different points.

## A graph for each triple

Fix a triple $F$. The blocks through $F$ pair the other 18 points.
On these nine pairs as vertices, colour the edge $PQ$ by $c\in F$
if $P\cup Q\cup\{c\}$ is a block, and leave the edge missing
if the completion lies outside $F$. Write $u$ for the number of
missing edges and $w$ for the number of triangles with three present
edges using exactly two colours.

Summing over the 1,330 triples gives

$$
 \sum_F u=D,\qquad \sum_F w\le 3D.
$$

Indeed $F\cup P\cup Q$ contains two blocks. The only possible
additional block consists of $P,Q$ and a point of $F$, since the
complementary pairs must be disjoint. Conversely two blocks in a
seven-set intersect in a unique triple.

For the inequality, suppose $PQ,PR$ are coloured $c$ and $QR$ has
a different colour $d$. Then $\{c\}\cup P\cup Q\cup R$ has exactly
two blocks. A third would have to complete $Q\cup R$ with a point
of $\{c\}\cup P$, but its completion is $d$. Given this seven-set,
we know the common triple of its blocks and the other two pairs $Q,R$.
Choose $c$ from the common triple in at most three ways. This fixes
$P$, and $d$ is determined by $Q,R$. The quadruple
$\{c,d\}\cup P$ then determines the remaining point of the original
$F$, since $F\cup P$ was a block. This proves the multiplicity bound.

## Restrictions on one colour

For $c\in F$ derive a quadruple system at $c$ and use its
[pair graph](pair-graph.md). The closed neighbourhood of the vertex
$F\setminus\{c\}$ consists of that vertex and the nine pairs above.
Edges between the nine in this pair graph are precisely those coloured
$c$. The local structure proved there gives three useful facts.

1. No vertex has degree seven in any one colour. Its closed
   neighbourhood in the pair graph would differ from the displayed
   matching by just one pair, impossible for perfect matchings.
2. Unless all 36 edges have colour $c$, at least four fail to have
   that colour. Indeed the missing graph on the nonidentical
   neighbourhoods has minimum degree two, and the three-edge case
   would give six quadruples on six points.
3. At most $21\cdot3\cdot10=630$ triples have all edges present and
   of a single colour. At each centre $c$, these require a vertex of a
   complete component of the pair graph. There are at most three such
   components at that centre, by the commuting swaps argument.

Only the local structure and component count are needed here.

## A nine-vertex inequality

We show $w+4u\ge16$ except in the single-colour complete case.
We can assume $u\le3$. Let $p$ be the largest size of a complete
monochromatic subgraph, which we take to be red.

**If $p\le4$**, each complete five-set has at least two triangles
using exactly two colours. To prove this, call such a triangle bad.
If there is no bad triangle, two edges of the same colour at a vertex
give a monochromatic triangle. Each further vertex has two edges of
the same colour into this triangle, or its three edges are all different.
In the latter case the edge matching the triangle's colour already
forces the other two to match it as well. In the former case the two
equal edges must match the triangle and again force the third. Hence
the entire five-set is monochromatic, a contradiction.

If the sole bad triangle has $AB,AC$ red and $BC$ blue, take either
remaining vertex $D$. A red $AD$ forces both $BD,CD$ red, and a blue
$AD$ forces both green. Either gives another bad triangle with $BC$.
So $AD$ is green and $BD,CD$ are blue. The edge between the two
remaining vertices must then be both green (using $A$) and blue
(using $B$), impossible.

At least $126-35u$ five-sets are complete. When $u=3$
we can add back at least six since each two missing edges belong to
at least five common five-sets, and each set hit three times requires
only one subtraction from the pairwise correction. Equivalently,
the correction is at least two thirds of the sum of pair overlaps.
Each triangle occurs in at most 15 five-sets. Thus for $u=0,1,2,3$
we have respectively $w\ge17,13,8,4$, as required.

**If $p\ge5$**, for a vertex outside the red clique let $r,a,b,h$
count its edges into the clique that are red, blue, green and missing,
respectively. We have $r<p$ by maximality. Triangles with two vertices
in the clique and the cost of the missing edges contribute

$$
 r(a+b)+\binom a2+\binom b2+4h
$$

to $w+4u$. These contributions do not overlap between outside vertices.
The following small minima and the five-set claim are checked independently
by [seven_sets.py](../scripts/seven_sets.py).

* For $p=5$ each of the four outside vertices contributes at least four.
* For $p=6$ each contributes at least four, and at least eight if
  $1\le r\le4$. To have total below 16 we therefore need every
  $r$ to be zero or five. If two or three are zero the cost is at
  least $6+6+4=16$. If exactly one is zero, some clique vertex sees
  both of the other outside vertices in red, giving forbidden red
  degree seven. If all three are five, their unique exceptions in
  the clique must coincide, since an exception occurring only once
  again gives degree seven. At least one edge among the three outside
  vertices fails to be red, or they extend the other five clique
  points to a red eight-set. That edge adds at least four, either
  from its absence or from five two-colour triangles.
* For $p=7$ every clique vertex is red-adjacent to both outside points
  or to neither, by the degree restriction. The two outside points
  therefore have identical red neighbours in the clique. If they each
  had at least six, at most three edges would fail to be red, contrary
  to restriction 2. Thus $r\le5$ and each contributes at least eight.
* For $p=8$ every clique vertex would have red degree seven or eight,
  forcing the complete red graph.

## Summation

At least $1330-630=700$ graphs satisfy the inequality. Consequently

$$
 11200\le\sum_F(w+4u)\le7D.
$$

Thus $D\ge1600$, and $D=47880-3t$ is divisible by three. This proves
$D\ge1602$ and $t\le15426$. By the first two moments at size seven,
the number of seven-sets containing no block is $20520-t\ge5094$.
