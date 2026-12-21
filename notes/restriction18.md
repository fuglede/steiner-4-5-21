# A symmetry bound after three deletions

**Theorem.** For any 18 surviving points of an $S(4,5,21)$, the
automorphism group of the induced 504-block packing has order dividing
**72**. We allow symmetries that do not extend to the three deleted points.

The [fixed-point argument](restriction-groups.md#eighteen-surviving-points)
gives divisibility by 288 and at most two fixed points for every
nonidentity element. We exclude a subgroup $G$ of order 16. This
suffices by Sylow's theorem and the existence of subgroups of every
smaller prime-power order in a finite $p$-group.

## A distinguished pair and three graphs

Recall the [three-deletion counts](three-deletions.md). Pair degrees
are 33 except for a perfect matching $M$ of degree 32. Triple degrees
are six or seven. The triples of degree seven are called terminal.
Each pair outside $M$ belongs to three terminal triples, each matched
pair to none. No uncovered quadruple contains two terminal triples.

As $M$ has nine edges, $G$ stabilizes one of them, say $P=\{x,y\}$.
Write $W$ for the other 16 points and $H$ for the subgroup fixing
$x,y$ individually. It acts freely on $W$ by the fixed-point bound.
Thus $G$ is regular on $W$ or has two orbits of size eight.

Separate the packing into four families.

* $\mathcal B$ consists of the 256 blocks inside $W$. Indeed every
  point of the packing has degree $(32+16\cdot33)/4=140$, giving
  $504-2\cdot140+32=256$.
* $Q_x,Q_y$ consist of the quadruples of $W$ forming a block with
  $x,y$ respectively. They are disjoint, and neither repeats a triple.
* $R$ consists of the 32 triples of $W$ forming a block with $P$.
  These triples repeat no pair.

Define three cubic graphs on $W$.

* $D$ consists of the pairs not covered by $R$. Each vertex occurs
  in six triples of $R$, covering 12 of its 15 incident pairs.
* $L_x$ consists of the pairs $e$ with $e\cup\{x\}$ terminal. Its
  degree at $u$ is three by the count at $\{x,u\}$. Define $L_y$
  analogously. Both avoid $M$.

Write $L=L_x+L_y$, with multiplicity. For pairs in $W$ use the same
symbols for graphs and their indicators. The pair degree in $Q_x$
is $6+L_x(e)-(1-D(e))$, by counting at the triple $e\cup\{x\}$.
Subtracting the contributions of $Q_x,Q_y,R$ gives

$$
 d_{\mathcal B}(e)=22-M(e)-D(e)-L(e). \tag{1}
$$

Every transposition $e$ of an involution acting freely on $W$ is
in $D$. Otherwise the third point of its triple in $R$ would be fixed.

## Counting inside two eights

Split $W$ into two eights. Call a set internal if contained in one
half. Suppose $M|_W$ is internal and every triple of $R$ meets both
halves. Then $R$ uses all 64 crossing pairs, so $D$ is internal too.
Let $l$ count internal edges of $L$, with multiplicity, and let $q$
count internal quadruples of $Q_x\cup Q_y$.

There are 56 internal pairs, so (1) gives total internal pair degree
$22\cdot56-8-24-l=1200-l$ in $\mathcal B$. A five-set containing
$r$ internal pairs contains $3r/2-5$ internal triples, by checking
the splits $5+0,4+1,3+2$. Thus the total internal triple degree in
$\mathcal B$ is $520-3l/2$. Counting in the full packing gives

$$
 520-3l/2+4q\ \ge\ 6\cdot2\binom83=672,
 \qquad q\ \ge\ 38+3l/8. \tag{2}
$$

Each of the four restrictions of $Q_x,Q_y$ to a half has at most
$\binom83/4=14$ members. In particular **if $l=48$, all four must
be Steiner quadruple systems of order eight**.

## Two orbits

Here $H$ has order eight and acts regularly on each half. Every point
of $W$ has a stabilizer of order two in $G$, with its nonidentity
element in $G\setminus H$. There are 16 incidences of a point with
such an element. Since each element fixes at most two points, all
eight elements of $G\setminus H$ are involutions fixing two points each.

Choose one such element $s$ fixing a point of the first half.
Since $(sh)^2=1$ for every $h\in H$, conjugation by $s$ inverts $H$,
so $H$ is abelian. Identifying this half with $H$ from the fixed
point, $s$ acts by inversion. Hence $H$ has only one involution
and is cyclic of order eight. On each half we have the rotations of
an octagon and all reflections, with the reflections interchanging
$x,y$. The matching is internal since every vertex is fixed by
a reflection and the only other fixed point is on the same octagon.

No triple of $R$ can be internal. Its eight rotations and their
reflections could not be 16 distinct triples with no repeated pair.
So a reflection stabilizes the triple. Its vertices then have the
form $a-d,a,a+d$ in cyclic coordinates, and rotation by $d$ repeats
a pair.

An internal quadruple of $Q_x$ cannot have a nontrivial rotational
stabilizer. It would contain two antipodal pairs, and some reflection
interchanges those pairs and preserves the quadruple, putting it in
$Q_y$ as well. The same holds for $Q_y$. Each of the four restrictions
therefore has size a multiple of eight, at most 14. This gives
$q\le32$, contradicting (2).

## A regular action

Identify $W$ with $G$ acting by left translation. For every subgroup
$K$ of index two, split $W$ into the two cosets of $K$. Every triple
orbit of $R$ has size 16, since a 2-group stabilizing a triple fixes
a vertex. Each of the two orbits uses zero or 32 crossing pairs.
With only 24 edges in $D$, the two orbits must use all 64. Thus $D$
is internal for **every** such split. Also $M|_W$ is internal, since
the partner of the identity is an involution by invariance of the
matching and all involution edges are in $D$.

Every five-set orbit in $\mathcal B$ has size 16 by the same
odd-cardinality argument. A five-set has an even number of crossing
pairs. Summing (1) on the crossing pairs therefore gives

$$
 32\ \bigm|\ \sum_{e\text{ crossing}}L(e). \tag{3}
$$

### The involutions

At the identity each involution gives a neighbour in $D$, so there
are at most three. There are an odd number by pairing elements with
their inverses. Suppose there is only one.

If $H=G$, the neighbours of the identity in $L_x$ are an inverse-closed
set of size three. It must include the unique involution, already the
matched neighbour. If $[G:H]=2$, take the split given by $H$. Inside
each half the same inverse-pairing argument gives even internal degree
in $L_x$, because its edges avoid the matching. The crossing degree
is constant on each half and thus one or three, the same on the two
halves by counting edges. As $L_y$ is a translate of $L_x$, $L$ has
16 or 48 crossing edges, contradicting (3).

There are therefore three involutions. They form a Klein four-group
$J$ with the identity. Indeed a central involution exists in a finite
2-group, and multiplying it by any other involution gives the third.
The subgroup $J$ is normal and lies in every subgroup of index two.
The quotient $G/J$ has order four and cannot be cyclic. A lift of a
generator would generate a proper subgroup of $G$ (which has three
involutions). This would be contained in a maximal subgroup, of index
two and containing $J$, a contradiction. So $G/J$ is a Klein four-group.

In fact $J$ is central. For $g\notin J$, $g^2$ is a nonidentity
element of $J$. Conjugation by $g$ fixes $g^2$. If it interchanged
the other two involutions, say $i,j$, we would have
$(gi)^2=jg^2 i=1$, impossible outside $J$.

### A split with all edges internal

The graph $D$ is the four complete graphs on cosets of $J$. For each
of its 16 edges $e$ outside $M$, an involution interchanges its ends
and fixes $x,y$ (as $J\le H$). It acts on the three terminal triples
at $e$, fixing at least one. Its third point is $x$ or $y$, and both
are impossible together since $P\cup e$ is uncovered. Thus $L(e)=1$.

Exactly $48-16=32$ edges of $L$, counting multiplicity, join distinct
$J$-cosets. There are three splits into two eights from the subgroups
of index two, and each of these edges crosses exactly two of them.
The three crossing totals sum to 64 and each is a multiple of 32 by
(3). At least one is zero. Apply (2) to this split. It forces disjoint
Steiner quadruple systems from $Q_x,Q_y$ on each half.

### Why the two quadruple systems cannot coexist

Take the half containing the identity and write it $A\cup B$, with
$A=J$, $B=gJ$ and $g\notin J$. The subgroup $J$ preserves each
quadruple system, and $g$ interchanges $A,B$ while preserving or
interchanging the two systems. Set $s=g^2\ne1$.

At least one system omits $A$ as a quadruple, by disjointness. The
complement of every quadruple in a Steiner quadruple system of order
eight is also a quadruple. Indeed a block meets $6(3-1)=12$ other
blocks in two points, accounting for all $4(7-1)=24$ incidences
with the other 13 blocks. The last block is disjoint. Thus the
chosen system omits $B$ as well.

Each pair in $A$ belongs to three quadruples in this system. Two of
them use the other two points of $A$ separately. The third pairs it
with an edge in $B$. The same argument starting in $B$ shows these
pairings give a bijection.

The bijection commutes with $J$. For each nonidentity $i\in J$, the
two edges $\{u,iu\}$ in $A$ must therefore be paired with the two
edges of the same form in $B$, since the stabilizer in $J$ of any
such edge is $\{1,i\}$. As $J$ is central, $g$ exchanges these
two sets of edges for each $i$.

* For $i=s$, the permutation $g$ on the four edges squares to the
  identity. It preserves either of the two possible pairings across
  $A,B$. Thus the image system shares quadruples with the original,
  so $g$ cannot interchange the two systems.
* For $i\ne s$, the square of $g$ interchanges the two edges on each
  side. Thus $g$ cycles the four edges and interchanges the two
  possible pairings. It cannot preserve the system either.

This exhausts the regular case and proves the theorem.
