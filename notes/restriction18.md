# A symmetry bound after three deletions

**Theorem.** For any 18 surviving points of an $S(4,5,21)$, the
automorphism group of the induced 504-block packing has order dividing
**72**. We allow symmetries that do not extend to the three deleted points.

The [fixed-point argument](restriction-groups.md#eighteen-surviving-points)
gives divisibility by 288 and at most two fixed points for every
nonidentity element. We rule out a subgroup $G$ of order 16.
The two-orbit case follows by parity. In the regular case a finite
enumeration gives seven final packings, all rejected by the
[leave kernel](three-deletions.md). This suffices since a 2-group
of order at least 16 contains a subgroup of order 16.

**Correction.** An earlier attempt to exclude order 16 by counting
alone missed quadruples split three and one. We count just the
internal five-sets in (2) below and check the extensions explicitly.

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
Let $l$ count internal edges of $L$, with multiplicity.

There are 56 internal pairs, so (1) gives total internal pair degree
$22\cdot56-8-24-l=1200-l$ in $\mathcal B$. A five-set containing
$r$ internal pairs contains $3r/2-5$ internal triples, by checking
the splits $5+0,4+1,3+2$. Thus

$$
 \sum_{T\text{ internal triple}}d_{\mathcal B}(T)
 =\tfrac32(1200-l)-5\cdot256=520-3l/2. \tag{2}
$$

Every triple of $W$ has degree between four and six in $\mathcal B$.
Indeed a triple has nine completing pairs in the full design, at
most five of which meet the five points outside $W$, and at most
six of which can fit among the 13 other points in $W$.
When $l=48$, the sum in (2) is $448=4\cdot 2\binom83$.
**Every internal triple then has degree four in $\mathcal B$.**

In particular each internal triple must occur in both $Q_x$ and
$Q_y$ to reach degree six in the packing on 18 points. This allows
quadruples meeting both halves. If $q,u$ count quadruples in
$Q_x\cup Q_y$ split $4+0$ and $3+1$ in either order, respectively,
then $4q+u=224$.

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

Thus the matched pairs on each octagon are its four antipodal
pairs. Let $z$ be the half-turn. All its transpositions are in $D$,
so the degree of any antipodal pair in $Q_x$ is six. Consequently
the number of $z$-invariant quadruples through that pair is even.

A $z$-invariant quadruple consists of two antipodal pairs. They cannot
be in the same octagon, since some reflection interchanges those pairs
and would put the quadruple in $Q_y$ as well. If there are $m$ such
quadruples through a specified antipodal pair of the first octagon,
there are $4m$ in total by rotation. The number $m$ is even. All other
quadruples of $Q_x$ have eight images under rotation since any nontrivial
rotational stabilizer contains $z$. This would make $|Q_x|$ divisible
by eight, whereas $|Q_x|=140-32=108$.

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
(3). At least one is zero. Apply (2) to this split. It forces every
internal triple to have degree four in $\mathcal B$.

## A shorter consequence without enumeration

Suppose now that a group $K$ of order 32 acts on the packing. Choose
a $K$-invariant matched pair $P$ by oddness as above. Its pointwise
stabilizer acts freely on $W$, hence has order at most 16. It therefore
has order exactly 16 and acts regularly. Take this stabilizer as $G$.
By the regular case it has exactly three involutions, forming $J$ with
the identity.

The stabilizer in $K$ of the identity vertex of $W=G$ has order two.
Its involution exchanges $x,y$ and acts on $W$ by an automorphism
$\alpha$ of $G$, since $G$ is normal in $K$. This automorphism has at
most two fixed elements. On $J$ it must exchange two involutions
$i,j$ and fix $d=ij$.

The induced involution or identity on the four cosets of $J$ fixes
$J$ and at least one other coset, say $gJ$. Write $\alpha(g)=gv$
with $v\in J$. Then $v\alpha(v)=1$, so $v=1$ or $v=d$. In the first
case $g$ is fixed. In the second $gi$ is fixed because $dj=i$. This
gives a third fixed point, a contradiction. Thus the group order
divides 144.


## Reducing the regular cases

Return to $|G|=16$. The three nonzero cosets of $J$ have well-defined
squares in $J\setminus\{1\}$. Choose representatives $a,b$ of different
nonzero cosets. They generate $G$, since every maximal subgroup has
index two and contains $J$. Their commutator is central and equals
$(ab)^2a^2b^2$, as each square has order two. Thus the three squares
cannot all agree. Otherwise $a,b$ and their common square would generate
at most eight elements, by moving every $a$ to the left of every $b$.

If the squares are distinct the commutator is trivial. If two agree,
choose $a$ with the unrepeated square and $b$ with the repeated square.
The commutator is $a^2$, so $b$ inverts $a$. Hence every group is
covered by one of the two laws, with $\tau=0,1$, on pairs modulo four

$$
 (u,v)(r,s)=(u+(-1)^{\tau v}r,v+s).
$$

In these coordinates $J$ consists of pairs of even entries. Refer to
its four cosets as cells. Their labels form $\mathbb F_2^2$. A
**direction** is a nonzero difference between labels. Write $d_0$
for the direction joining the cells on the same side of the split
with $l=48$.

### The 16 orbits of internal five-sets

The cell sizes of a block in $\mathcal B$ can only be $311$, $221$
or $2111$. A quadruple with a nontrivial stabilizer cannot occur
in such a block, since its unique fifth point would be fixed in $W$.
This forbids an entire cell. It also forbids $32$, since among the
three points in one cell some pair has the same difference in $J$
as the pair in the other cell.

Let $a,b,c$ count the three types in orbits of size 16, in the order
just given. The 16 triples lying within a cell, counted over all cells,
have degree four, so $a=4$. Each of the 24 within-cell pairs has
degree 20 by (1). Thus

$$
 a+b+c=16,\qquad 3a+2b+c=30,\qquad (a,b,c)=(4,6,6).
$$

For direction $d$, let $a_d$ count $311$ orbits in which the singleton
cells have difference $d$, and $b_d$ count $221$ orbits in which the
two doubled cells have difference $d$. There are 32 pairs joining
cells in this direction. Their total degree divided by 16 is 44,
except at $d_0$ where it is 42 since all 32 between-cell edges of
$L$ go in this direction. In $311$ a block contributes one such
pair if counted in $a_d$, three otherwise. In $221$ it contributes
four if counted in $b_d$, two otherwise. In $2111$ it contributes
three. Thus

$$
 3a-2a_d+2b+2b_d+3c=44-2\mathbf1_{d=d_0},
 \qquad b_d=a_d+\mathbf1_{d\ne d_0}.
$$

### Enumeration

The [C++ checker](../scripts/restriction18.cpp) works with full
orbits under left multiplication. It takes only five-set orbits
without repeated quadruples. It rejects every overlap between chosen
orbits.

1. Choose four $311$ orbits and $d_0$. Reduce by automorphisms of
   $G$, generated here as a list by trying all images of $a,b$ and
   checking bijectivity and the multiplication table. Keep the least
   tuple of direction and sorted orbit representatives.
2. Choose six $221$ orbits with the computed $b_d$. Then choose the
   six $2111$ orbits grouped by the difference $i\in J$ of their
   doubled pair. Each $i\ne1$ needs ten occurrences among all 16
   block representatives, since its eight pairs have degree 20.
   For an early check, fix $i$ and a direction $d$. There are two
   triple orbits consisting of an $i$-pair and a point in the cell
   at difference $d$. Each remaining $2111$ with double of difference
   $i$ contributes one incidence to these two orbits combined. Their
   degree sum must reach at least eight, exactly eight at $d_0$.
   At the end check all pair and triple bounds.
3. For each base $\mathcal B$ try each of the three possible matching
   differences in $J$. For $R$ take two triple orbits covering all six
   between-cell pair orbits exactly once. There are 16 choices.
4. Choose $Q=Q_x\cup Q_y$ as an invariant family, initially ignoring
   its split. Only quadruples unused by $\mathcal B$ and avoiding the
   triples of $R$ are available. For every pair $e$ require
   $d_Q(e)=33-M(e)-d_{\mathcal B}(e)-d_R(e)$. For every triple $T$
   require $d_Q(T)\le2$ and
   $6\le d_{\mathcal B}(T)+\mathbf1_{T\in R}+d_Q(T)\le7$, with upper
   bound six if $T$ contains a matching edge. Branch on including
   or excluding an orbit in a row still needing coverage. Once all
   lower bounds are attained, the exact pair counts forbid further
   additions.

The [Python checker](../scripts/restriction18.py) expands the emitted
representatives using just the two generators. Two quadruples sharing
a triple must go to opposite sides of the split. Test the resulting
graph for bipartiteness, then try **all** choices of sides per component
up to a global exchange, even without requiring symmetry. Check the
packing and all degrees directly and construct the extension matrix.

| $\tau$ | Starts after step 1 | Bases | Combined families | Bipartite | Final packings | Binary nullities |
|---:|---:|---:|---:|---:|---:|---|
| 0 | 304 | 37 | 217 | 8 | 3 | 0, 1, 12 |
| 1 | 895 | 119 | 668 | 25 | 4 | 1, 2, 5, 6 |

These are counts in the stated enumeration, allowing isomorphic
repetitions. In every final packing at least **164 of the 540 leave
coordinates** vanish on the entire binary kernel. Thus none admits
an extension. This excludes order 16 and proves the theorem.

## Reproduction

From the repository root run

~~~sh
c++ -std=c++20 -O3 scripts/restriction18.cpp -o /tmp/check-restriction18
/tmp/check-restriction18 > /tmp/restriction18.txt
python3 scripts/restriction18.py /tmp/restriction18.txt
~~~
