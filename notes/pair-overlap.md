# Common triples and four disjoint blocks

For each pair of points $e$, the triples $T$ for which $e\cup T$
is a block form a Steiner triple system on the other 19 points.
For disjoint pairs $e,f$ let $a(e,f)$ count the triples common to
these two triple systems. Count each unordered choice $\{e,f\}$ once.
Write $M$ for the number of [four-block matchings](matchings.md).

**If all overlaps $a(e,f)$ are at most seven, then $M\ge1365$.**
If $M=0$, all of the following hold.

* At least seven choices of $\{e,f\}$ have overlap at least eight.
* There are at least 256,980 ways to choose $\{e,f\}$ and three
  distinct triples common to their two systems.
* Some star has at least 901 four-cycles in its [pair graph](pair-graph.md).

These are necessary conditions. It remains open whether $M=0$ is possible.

## A design on ten-sets

Take the multiset of unions of two disjoint blocks, once for each
unordered splitting. Write $d(S)$ for the number of these unions
containing $S$, with multiplicity. For a quadruple $Q$, let $m(Q)$
be the sum of the three overlaps for the three partitions of $Q$
into pairs. Then

$$
 d(T)=13824\quad(|T|=3),\qquad d(Q)=5384-m(Q)\quad(|Q|=4).
$$

Thus these 153,216 ten-sets form a $3$-design with repetitions.
The departure from a $4$-design is measured exactly by the variation
of $m(Q)$ around its mean of eight.

Indeed the blocks through a triple pair the other 18 points.
Choosing two of the nine pairs gives one common triple for those
pairs, so

$$
 \sum_Q m(Q)=\sum_{\{e,f\}}a(e,f)=\binom{21}3\binom92=47880.
$$

For any block $B$ there are 256 blocks disjoint from it. Among them
80 go through any specified point outside $B$. The latter count is
$285-5\cdot57+10\cdot9-10$, since a different block cannot meet
$B$ in four points. A triple in a splitting can lie on one side,
or have two points on one side and one on the other. This gives

$$
 d(T)=9\cdot256+3(57-9)\cdot80.
$$

For $Q$, the $4+0$ and $3+1$ cases give $256+4(9-1)\cdot80$.
For $2+2$, fix one partition $e,f$ and put $e$ on the first side.
There are $57-2\cdot9+1=40$ first blocks $B$ through $e$ avoiding
$f$, so $a(e,f)\le40$. For each $B$ there are
$57-5\cdot9+10=22$ choices for the second block through $f$,
less one for each triple $U\subset B$ with $U\cup f$ a block.
Count these subtractions over all 40 choices.

* If $U$ avoids $e$, the first block is $e\cup U$, giving $a(e,f)$.
* If $U$ contains $e$, its remaining point is the completion of $Q$.
  Exactly eight of the nine blocks through $U$ avoid $f$.
* If $U$ contains just $x$ of the two points of $e$, the matching
  through $f\cup\{x\}$ gives eight pairs avoiding the other point of
  $e$. Each pair together with $e$ has a unique completion. This
  completion avoids $f$, since otherwise a quadruple of $U\cup f$
  would occur twice. The two choices of $x$ give 16 subtractions.

Adding $40\cdot22-24-a(e,f)$ for each partition proves the formula.

## Four-block configurations

Let $X$ count pairs of splittings of the same ten-set as in
[the matching bound](matchings.md), and $Y$ count four-cycles in
the 21 pair graphs combined. A cycle is counted without a starting
point or orientation and may have chords. We have

$$
 C=\sum_{\{e,f\}}\binom{a(e,f)}2=X+2Y.
$$

In fact, two distinct common triples $U,V$ meet in at most one point.
If disjoint, the four blocks $e\cup U,f\cup U,e\cup V,f\cup V$
give two splittings. Conversely, in two splittings the intersection
sizes between blocks from different splittings are two and three,
recovering the pairs and triples uniquely.

If $U,V$ meet at $x$, the four pairs $e,U\setminus\{x\},f,
V\setminus\{x\}$ give a cycle in the pair graph at $x$. Conversely
the opposite vertices of any four-cycle are disjoint pairs of points.
If they shared a point, the two quadruples through a neighbouring
vertex would repeat a triple. Thus each choice of opposite vertices
gives an overlap, counting each cycle twice.

These two configurations have profiles `b000023003200000` and
`c000022002200001`, respectively, in the [four-block method](four-blocks.md).
In particular $X$ and $Y$ are variables one and seven. In the second
profile the common point and the four disjoint pairs can be read off
from the intersections, so the four blocks determine the cycle.

## Certificates

Run `python3 scripts/pair_overlap.py` from the project root.
The [checker](../scripts/pair_overlap.py) verifies the two profiles
and their multiplicities. It combines the nonnegative counts numbered
4, 13 and 14 with ten squares for each of two inequalities, using
the shapes and integer vectors in `WITNESSES`. As in
[the earlier certificate](matchings.md#certificate), it solves for
positive weights and a slope $s$ and checks every coefficient of
$C+sM-c$ or $Y+sM-c$, using rational arithmetic. The results are

| Quantity | Lower bound $c$ | Slope $s$ |
|---|---:|---:|
| $C+sM$ | $386746414942054375261583845/2612540744491678689271$ | $9944543354042654684942/3087548152581074814593$ |
| $Y+sM$ | $9952814689832733740266144410/526032657815704113014743$ | $283884393892029560311817/286926904263111334371678$ |

If $a\le7$ then $\binom a2\le3a$. Applying this to all overlaps
would give $C\le143640$, requiring $M\ge1365$ by the first row.
When $M=0$, we have $C\ge148035$. Each overlap can contribute at
most $\binom{40}2-3\cdot40=660$ towards the excess of at least
4,395. Thus at least seven overlaps must exceed seven. Also
$\binom a3-4\binom a2+7a=a(a-7)(a-8)/6\ge0$, giving
$4\cdot148035-7\cdot47880=256980$ choices of three common triples
as a lower bound. Finally the second row implies $Y\ge18921$
in this case. Dividing by 21 gives the four-cycle assertion.
