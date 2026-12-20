# A triangle bound for every derived quadruple system

Consider any Steiner
quadruple system on 20 points. Make a graph $H$ whose vertices are the
190 unordered point pairs, joining two if their union is a quadruple
of the system. Then $H$ has at most **1,872 triangles**.

## Local structure

Write $N_e$ for the **closed** neighbourhood of a vertex $e$. As a set
of point pairs it is a perfect matching of the 20 points, since every
triple extending $e$ belongs to exactly one quadruple. In particular
$|N_e|=10$. Write $m_e$ for the number of missing edges in the subgraph
on $N_e$. There are $36-m_e$ triangles through $e$, by counting adjacent
pairs among its nine neighbours.

Group vertices with identical closed neighbourhoods into classes.
Each class is a clique. Fix one class $C$ of size $s$, with common
neighbourhood $N$ and common value $m$. Let $R=N\setminus C$. The
missing edges in $N$ lie within $R$. For each $f\in R$, the number of
these missing edges at $f$ is $|N\setminus N_f|\ge2$, since two
different perfect matchings cannot differ in just one pair. Thus either
$s=10$ (a complete component), or $s\le 7$ and $m\ge10-s$.

In fact $s=7$ is impossible. The remaining three pairs $P,Q,R'$ would
be mutually nonadjacent. The perfect matching at $P$ would then include
the seven common pairs, $P$ itself and two pairs joining $Q$ to $R'$.
This gives two quadruples within the six points, containing $P$ and
one point from each of $Q,R'$. Repeating at the other two pairs gives
six distinct quadruples on these six points. At most three are possible,
since their complementary pairs must be disjoint to avoid repeating a
triple.

## Averaging the missing edges

Outside the complete components, the mean of $m_e$ is at least $36/5$.
To prove it, consider a class with $m\le7$. Its size is between 3 and 6.
For each $f\in R$, at least two vertices of $N_f$ lie outside $N$.
They are nonadjacent to all of $C$, giving $m_f\ge 2s$.

For $s=3$, equality $m=7$ forces the missing edges to form a 2-regular
graph on the seven vertices of $R$. Exactly two of those vertices are
absent from $N_f$, so at least $7-4=3$ missing edges remain inside
$N_f\cap N$. Together with the six just counted this gives $m_f\ge9$.
In particular no two different classes with $m\le7$ are adjacent.

To raise the values on $C$ to $36/5$, take an equal amount
$s(36/5-m)/(10-s)$ from each vertex of $R$. The following upper bounds
use $m\ge10-s$.

| $s$ | amount taken per neighbour, at most | $m_f$ at least |
|---:|---:|---:|
| 3 | $3/35$ | 9 |
| 4 | $4/5$ | 8 |
| 5 | $11/5$ | 10 |
| 6 | $24/5$ | 12 |

Any vertex contributing once retains at least $36/5$. If a vertex $f$
contributes to two classes, neither can have size 3. In that case $f$
would have only two neighbours outside that class's closed neighbourhood,
whereas the entire other class must be outside. Thus both classes have
size at least four, and there cannot be a third since $f$ has degree
nine. All edges between the two classes are missing inside $N_f$, so
$m_f\ge16$. Neither class can have size 6 since the other has size
at least 4. Thus $f$ gives at most $2(11/5)$, again retaining at least
$36/5$. This proves the mean bound.

## Complete components

Each complete component gives a perfect matching $M$ and hence a
permutation swapping the partners. Two such permutations commute.
Indeed, for a pair of the second matching, its two points belong to
different pairs in the first. The union of these latter pairs is a
quadruple, so the two images under the first permutation must themselves
form a pair in the second matching.

If there are $q$ such components, the swaps generate an elementary
abelian 2-group. Every orbit on points has size at least $q+1$ since
each point has $q$ distinct partners, and each orbit size is a power
of two. Thus $q\le3$, as 20 is not divisible by eight.

For $q\le2$, at least 170 vertices are outside the complete components.
The sum of all $m_e$ is therefore at least $170(36/5)=1224$. For $q=3$
the argument below gives at least $160\cdot8=1280$.

## When there are three complete components

The point orbits under the three swaps have size 4 or 8. On a four-point
orbit each point is paired to the other three by the swaps. An eight-point
orbit can be labelled by the binary cube with the swaps flipping the
three coordinates, since the elementary abelian group has order eight
and acts regularly there.

In what follows take only neighbourhoods outside the complete components.
They contain no pair belonging to a swap. Every $N_e$ contains the three
images of $e$ by the swaps. Indeed the union of $e$ and any one image
is the union of two pairs from that swap, hence a quadruple. In
particular, a pair joining two four-point orbits forces four pairs
between those same orbits in its neighbourhood.

Call a pair joining a four-point orbit to a cube mixed. We first show
that a mixed pair $e$ has $m_e\ge8$. Its three images are mutually
nonadjacent. For any two images, their endpoints on the four-point
orbit are paired by one of the swaps, while their cube endpoints are
at distance two. Such a union cannot be a quadruple, since a pair in
a complete component can be completed only by a pair of the same swap.

Write $x$ for the cube point of $e$. Each of the three points at
distance two from $x$ occurs in one of the six remaining pairs of
$N_e$. It is a cube neighbour of two of the three images of $x$.
Thus its pair cannot be adjacent to either corresponding image of $e$.
Indeed, the two cube points would force the remaining pair to be
from the same swap, but no points of the four-point orbit remain.
This counts six further missing edges with multiplicities. At most two
of the three distance-two points can be paired together, and their
sets of two forbidden images overlap in just one. This proves the
bound $3+5=8$.

We now show that a class with $m\le7$ has size at most three in this
case. None of its vertices is mixed. For any member of the class,
its three images must all lie in the common neighbourhood $N$.
Consequently any endpoint of a class member in a cube must avoid
the cube points used by mixed pairs of $N$ **and all their cube
neighbours**. The images of this class member cannot themselves be
mixed. Also, a pair internal to a cube forces at least three internal
pairs in its neighbourhood, since its endpoints and their cube
neighbours occupy at least six points.

* **Five four-point orbits.** Every neighbourhood contains four pairs
  between two orbits and six pairs among the remaining three orbits.
  The latter consist of two per orbit pair by counting endpoints.
  Pairs of different types among these six cannot be adjacent. Two
  endpoints in a common orbit would force the other two endpoints to
  be in the same orbit as one another. This gives 12 missing edges.
* **One cube and three four-point orbits.** With no mixed pairs in $N$,
  the same count among the three four-point orbits gives 12 missing
  edges. Otherwise the mixed pairs exclude at least four cube points
  from use as class endpoints, leaving room for at most two internal
  cube members. A class member joining two four-point orbits would
  force four pairs there, leaving four pairs joining the third orbit
  to the cube and two internal cube pairs. Each of those internal
  pairs must be adjacent to every class member. For the four class members
  required to attain size four, no internal cube member could occur
  since only two cube pairs remain in $N$. Thus all four would join
  the first two orbits. Each internal cube pair would need all four
  of these in its neighbourhood, giving $4+3+4>10$.
* **Two cubes and one four-point orbit.** Four mixed pairs in $N$
  exhaust the four-point orbit. If they use both cubes, the number
  of possible class endpoints is at most five. In a cube, one, two
  or three distinct points together with their neighbours cover at
  least four, six or seven points respectively. For two points the
  closed neighbourhoods intersect in at most two points. For three,
  two missed points would require all three chosen points to lie
  outside the union of two closed neighbourhoods.
  If all four mixed pairs use the same cube, at most one possible
  class endpoint remains there. A class member joining the cubes
  would force four pairs between them, leaving room for only two
  internal pairs in the other cube. To attain size four the class
  must therefore consist of four pairs internal to the other cube.
  The remaining two pairs are internal to the first cube. Each
  requires the four class members, at least three pairs internal
  to its own cube and four mixed pairs in its neighbourhood, again
  impossible.

Thus the only possible classes below 8 have size three and value seven.
Their seven outside neighbours each have value at least nine and cannot
be shared, as seen in the averaging argument. Giving $3/7$ from each
of these neighbours raises the class to eight. This proves the claimed
mean bound when $q=3$.

## Conclusion

The number of triangles in $H$ is at most

$$
 \frac{190\cdot36-1224}{3}=1872.
$$

Derive a quadruple system at each point by deleting that point from
the blocks through it. Three blocks inside a seven-set have three
disjoint complementary pairs, leaving a unique common point. In the
system derived there, the three pairs give a triangle. Conversely
every such triangle consists of disjoint pairs, and the unions of
two at a time give three derived quadruples. Summing the bound over all 21 points gives
39,312. The [moment count](moments.md) already gives a stronger bound
of 15,960. The [coloured graph argument](seven-sets.md) uses interactions
between different derived systems to improve that bound.
