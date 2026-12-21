# Disjoint blocks and splittings of ten points

Write $M$ for the number of unordered collections of four disjoint
blocks. Each leaves a single point uncovered. For a ten-set $S$ let
$h(S)$ count its splittings into two disjoint blocks, ignoring order.
Let $X=\sum_S\binom{h(S)}2$. Every solution satisfies

$$
 X+\frac{51}{40}M > 108808.
$$

In fact the exact inequality below has a slightly better slope and
constant. It gives the following alternatives.

* If no four blocks are disjoint, there are at least **108,809** pairs
  and **21,468** triples of distinct splittings of the same ten-set,
  summed over all ten-sets.
* If every ten-set has at most two splittings, there are at least
  **25,269** four-block matchings. If each has at most one splitting,
  there are at least **85,385**.

Moreover, **each** four-block matching admits an odd number of blocks
through the omitted point that meet all four blocks. The last statement
has a direct parity proof that extends to incidence forests.
The [common triple bounds](pair-overlap.md) give further conditions
on the stars and the derived triple systems if $M=0$.

## Counting the splittings

Each block has 256 blocks disjoint from it, by inclusion-exclusion on
its five points. Hence

$$
 \sum_S h(S)=1197\cdot256/2=153216.
$$

Two distinct splittings of a ten-set have four distinct blocks.
The intersection sizes between the two sides of one splitting and
the two sides of the other must form a matrix with row and column sums
five and entries at most three. After reordering, its rows are $(2,3)$
and $(3,2)$. Each block has exactly one disjoint partner among these
four, so the set of four blocks determines the two splittings.
Consequently $X$ is exactly the first variable in the
[four-block certificate](four-blocks.md), with profile
`b000023003200000`.

Using the same permutation counts $N(v)$, the four-block matching count
is given by

$$
 M=\frac{N(1,5,5,0,5,0,0,0,5,0,0,0,0,0,0,0)}{4! (5!)^4}.
$$

## Certificate

Run `python3 scripts/matchings.py` from the repository root.
The [script](../scripts/matchings.py) computes $M$ by the recursion
in [the four-block proof](four-blocks.md). As nonnegative linear forms
it takes the fourth and last counts in `TYPES` and eleven squares
specified by `WITNESSES`, using the same definitions of shape and
replacement as in that proof.

It solves for a linear combination of these thirteen rows with
nonconstant coefficients equal to those of $X+s M$, also solving
for $s$. It checks all thirteen multipliers are positive and that
the full combination equals $X+s M-c$, where

$$
 s=\frac{239925552858861534289570090}{188274420463711337478400017},
 \qquad
 c=\frac{75114703257220145392155233579106}{690339541700274904087466729}.
$$

The rational comparisons $s<51/40$ and $c>108808.34$ give the
displayed inequality. For $M=0$ we have $X\ge108809$. Since
$3\binom h3\ge 2\binom h2-h$ for all nonnegative integers $h$,

$$
 \sum_S \binom{h(S)}3
 \ge \left\lceil\frac{2\cdot108809-153216}{3}\right\rceil=21468.
$$

If $h(S)\le2$ always, then $X\le153216/2$. If $h(S)\le1$ always,
$X=0$. Substitute these upper bounds into $M\ge(c-X)/s$ and round up.

## Extending forests

Form the bipartite incidence graph of all 21 points and a chosen
collection of $r$ blocks, keeping isolated points. If it is a forest,
it extends to a spanning incidence tree in an **odd** number of ways,
where we count unordered sets of additional blocks.

Each component with $a$ block vertices has $4a+1$ points by counting
edges. Contract the components to $21-4r=4k+1$ vertices, where
$k=5-r$. Retain each further block that meets five distinct components,
recording its original identity. Only these blocks can extend the
forest to a tree.

Every four distinct contracted vertices lie in an odd number of
retained blocks. Indeed, the number of ways to choose a point from
each is odd. Complete each choice to a block. A block meeting just the
four components is counted twice because one component supplies two
points. Each retained block through the four is counted once.

Choose a root vertex and partition the other $4k$ vertices into $k$
quadruples. There are an odd number of partitions, since at each step
the least remaining vertex has $\binom{4j-1}{3}$ choices of partners
when $4j$ vertices remain, and this binomial coefficient is odd.
Label each quadruple with a retained block containing it. These choices
give an odd total. A block cannot occur twice since two quadruples
are disjoint.

To count how often a fixed set of $k$ labels occurs, orient the edges
of its contracted incidence graph. Direct each nonroot vertex towards
the block labelling its quadruple, and each block towards its fifth
vertex. This gives outdegree one everywhere except at the root,
where it is zero. Conversely such orientations recover the labelled
partition.

In a graph admitting such an orientation, the component of the root
is a tree, by its edge count, with a unique orientation towards the
root. Every other component is unicyclic. It has two orientations,
according to the direction of its cycle, with all remaining edges
pointing towards the cycle. Thus only spanning trees contribute to the
parity, each exactly once. Expanding the contracted components gives
the stated extensions of the original forest.

Four disjoint blocks give four components of size five and one isolated
point. Here the odd number of extensions also follows immediately from
the observation about four contracted vertices.
