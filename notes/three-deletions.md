# An exact extension test after deleting three points

Let $\mathcal P$ be a packing of 504 five-sets on a set $U$ of 18 points.
Here packing means that no quadruple occurs twice. Write $d(S)$ for
the number of members of $\mathcal P$ containing $S$. The **leave**
$\mathcal Q$ consists of the $3060-5\cdot504=540$ uncovered quadruples.

**Theorem.** The packing extends to an $S(4,5,21)$ if and only if

1. $d(E)\le33$ for every pair and $d(T)\ge6$ for every triple, and
2. the following binary matrix has two kernel vectors whose supports
   together contain every column. Its columns are the members of
   $\mathcal Q$. For each triple $T$ of degree six take the row
   indicating the members of $\mathcal Q$ containing $T$.

The matrix has 672 rows when the degree tests pass. Each two-dimensional
subspace of its kernel with full support gives exactly one extension up
to permutation of the three new points. Thus when the rank is 538 we
need only check that every coordinate occurs somewhere in a kernel basis.
A larger rank rules out extension.

## Necessary conditions

Let $F$ be the set of three deleted points. Inclusion-exclusion using
the replication numbers $1197,285,57,9,1$ gives $1197-3\cdot285+
3\cdot57-9=504$ internal blocks. For pairs and triples in $U$ it gives

$$
d(E)=57-3\cdot9+3-\mathbf1_{E\cup F\text{ is a block}},
\qquad
d(T)=9-3+\#\{B:T\subset B,\ |B\cap F|=2\}.
$$

Colour each leave quadruple with the point in $F$ that completes it.
The $15-2d(T)$ leave quadruples through any triple have distinct colours.
This is either three or one. Identify the colours with the three nonzero
binary pairs. Three nonzero binary pairs are distinct exactly when their
sum is zero. The two colour coordinates thus give the two required
vectors.

## The forced matching

Now assume only the degree bounds. Packing gives $d(T)\le7$.
Call the triples of degree seven **terminal**. Each has a unique leave
quadruple. If $h_E$ is the number of terminal triples on a pair $E$,
then

$$
3d(E)=16\cdot6+h_E.
$$

Thus $d(E)$ is 32 or 33, and $h_E$ is zero or three respectively.
Let $M$ consist of the pairs of degree 32. It has
$33\binom{18}2-10\cdot504=9$ edges. Its degree at every point $x$
is $17\cdot33-4d(\{x\})$, which is one modulo four. Hence $M$ is
a perfect matching. The 144 other pairs each lie in three terminal
triples, so there are 144 terminal triples and $816-144=672$ matrix rows.

## Recovering the blocks

Take two kernel vectors with full combined support. They give a colour
on each leave quadruple such that the colours through every nonterminal
triple are distinct. The vectors must be independent, since no all-ones
vector solves a row of weight three.

For any pair $E$, make a graph on the 16 points outside $E$ in $U$.
Give $xy$ the colour of $E\cup\{x,y\}$ whenever that is a leave
quadruple. Every vertex has degree three or one. At degree three
each colour occurs once. If $E\notin M$, there are exactly three
degree-one vertices. Each colour occurs at an even number of vertices
in total, and at all 13 vertices of degree three. Hence **each colour
occurs at exactly one of the three leaves**. For $E\in M$ there are
no degree-one vertices.

Adjoin the following blocks.

* Add each leave quadruple together with its colour.
* For every terminal triple add it together with the two colours missing
  at that triple.
* For every pair in $M$ add it together with $F$.

These additions number $540+144+9=693$. Quadruples with zero or one
new point are covered exactly once by the first two rules and the
original packing. A quadruple with two new points and an old pair
$E\notin M$ is covered once by the terminal triple at $E$ having the
third colour, by the graph argument. For $E\in M$ the last rule covers
it instead. Quadruples with three new points are covered exactly once
since $M$ is a perfect matching.

The construction is forced by the colours. A change of basis of the
two-dimensional subspace induces an arbitrary permutation of the three
nonzero binary pairs. This proves the claimed correspondence.

## Consequences

* No leave quadruple contains two terminal triples. Such triples would
  share a pair and have the same colour, contradicting the graph
  argument. Thus 144 columns have weight three and 396 have weight four.
* If the extension is unique up to relabelling $F$, every automorphism
  of the packing extends. Indeed its action on the leave preserves the
  partition into colour classes. The induced permutation on $F$ and
  the two recovery rules give the extension. There are also
  [restrictions without uniqueness](restriction-groups.md).
* In nullity three, there are at most two extensions up to relabelling
  $F$. To see this in the extendible case, form the three-row matrix of
  a kernel basis. Its columns are nonzero and span $\mathbb F_2^3$.
  Each column belongs to a triple of distinct columns summing to zero,
  by a row of the test matrix. At least two different such triples are
  needed to span, giving at least five distinct columns. Each
  full-support plane of kernel vectors corresponds to a nonzero normal
  vector missing from the columns, leaving at most two options.

## Verification and use

Run the [checker](../scripts/three_deletions.py) from the project root.

~~~sh
python3 scripts/three_deletions.py
python3 scripts/three_deletions.py packing.json
~~~

With a file, give a JSON array of 504 arrays of five distinct integers
from 0 through 17. On success the program prints a full system on 0
through 20 after checking all 5,985 quadruples. It uses binary
elimination followed by assigning nonzero binary pairs to the free
coordinates in order. It rejects a zero image as soon as the last
contributing coordinate has been assigned. This last step can be
exponential in nullity.

Without input it checks examples of orders 11 and 23, generated in
the script and verified by direct quadruple coverage. For order $n$
and $m=n-3$ surviving points, the upper pair degree is
$m(m-8)/6+3$ and the lower triple degree is $m/2-3$, by the same
inclusion-exclusion. The graph argument works unchanged with $m-2$
vertices. The checker uses one deletion per orbit under the generating
affine group, reconstructs all extensions, and recovers the original
system uniquely up to the three labels in every case.

| Order | Deletion orbits checked | Leave size | Binary nullity |
|---|---:|---:|---:|
| 11 | 3 | 30 | 3 |
| 23 | 7 | 765 | 2 |

The test decides a specified packing. It does not show whether an
extendible packing on 18 points exists.
