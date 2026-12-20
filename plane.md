# A restriction on extensions of the lines of PG(2,4)

Suppose a Steiner system \(S(4,5,21)\) contains all 21 lines of the projective
plane \(P=\mathrm{PG}(2,4)\) as blocks. For each triple \(T\) on a line \(L\),
the blocks through \(T\) other than \(L\) give a perfect matching of the 16
points outside \(L\). Indeed, each \(x\) outside \(L\) determines one block
through \(T\cup\{x\}\), and a second block containing four points of \(L\)
would violate uniqueness. Call \(L\cap xy\) the direction of a matched pair
\(\{x,y\}\), where \(xy\) denotes the line through \(x,y\).

**Claim.** There is some \(T\) whose matching uses a direction \(c\in T\)
and also uses a different direction.

In particular one cannot extend the plane by choosing a single direction
for each matching, even with arbitrary choices of the pairs in that
direction. This rules out a construction in which each matching is an
affine involution of the affine plane \(P\setminus L\) over \(\mathbb F_4\).
In fact, such a map \(x\mapsto Ax+b\) satisfies \((A-I)^2=0\) and
\((A-I)b=0\) in characteristic two. If \(A-I\ne 0\), its image and kernel
are the same one-dimensional space, so the map has a fixed point.
Therefore a matching of this form is a translation.

The claim is conditional on the inclusion of the lines. It leaves open
both more general extensions of the plane and the unrestricted existence
question.

## Counting the types of blocks

Apart from lines, a block has at most three points on any line. Two
collinear triples in a block must meet in one point, and their union cannot
contain a third collinear triple. Indeed, any other line meets the first
two in at most two points altogether. Call a block of this type a bowtie,
the shared point its center, the two triples its legs and the other four
points its ends. The other types are blocks with one collinear triple and
5-arcs, meaning five points with no collinear triple.

Write \(x,y,z\) for the numbers of blocks with one collinear triple,
bowties and 5-arcs, respectively. Counting quadruples gives 1197 blocks,
and counting the eight matching pairs per collinear triple gives
\[
 x+y+z=1197-21=1176,\qquad x+2y=21\cdot 10\cdot8=1680.
\]
Hence \(y=504+z\).

Every 4-arc lies in exactly one 6-arc, also called a hyperoval.
To see this, take the first three points as coordinate points and
rescale the coordinates so the fourth is \((1,1,1)\). A fifth point
must have pairwise distinct nonzero coordinates to avoid the six lines
through the original pairs. Up to scaling there are exactly two choices,
\((1,\omega,\omega^2)\) and \((1,\omega^2,\omega)\), where
\(\omega^2+\omega+1=0\). Their joining line has equation
\(X+Y+Z=0\), which contains none of the original four points.
This proves the assertion and also shows that each 5-arc has a unique
hyperoval containing it.

There are
\[
 \binom{21}4-21\left(\binom54+\binom53\cdot16\right)=2520
\]
4-arcs, hence \(2520/15=168\) hyperovals. By transitivity of coordinate
changes on point pairs, each pair lies on
\(168\binom62/\binom{21}2=12\) hyperovals. At most one 5-arc block can
lie in each hyperoval, because two would share four points. In particular
\(z\le 168\). Each line meets a hyperoval in zero or two points, since
through a point of the hyperoval the other five points use all five
lines. For a fixed line, \(10\cdot12=120\) hyperovals meet it, leaving
48 disjoint from it.

## Two local counts

Write \(Y_p,Z_p\) for the numbers of bowties and 5-arc blocks through
a point \(p\). There are 285 blocks through \(p\), by counting quadruples
through \(p\). The matchings for triples containing \(p\) yield
\(5\cdot6\cdot8=240\) occurrences. The matchings for triples whose line
misses \(p\) yield \(16\cdot10=160\) occurrences of a pair containing
\(p\). Together they count each one-triple block through \(p\) once
and each bowtie through \(p\) twice, once per leg. Adding the five lines
through \(p\) gives
\[
 285=5+240+160-Y_p+Z_p,\qquad Z_p=Y_p-120.
\]

For distinct points \(p,q\) let \(L=pq\). Among bowties containing
both, let \(E\) count those with center off \(L\), and \(B_p,B_q\)
those centered at \(p,q\), respectively. Let \(N\) count blocks with
one collinear triple whose line misses both points and that contain
both points. Write \(Z_{pq}\) for the number of 5-arc blocks through
the pair.

There are 57 blocks through the pair by counting quadruples. Besides
\(L\), there are \(3\cdot8=24\) blocks with a collinear triple containing
the pair, and \(E\) bowties in which they are ends on distinct legs.
For each of the four other lines through \(p\), each of the six triples
on it containing \(p\) gives a block using \(q\) in the matching.
Of these 24 occurrences, precisely \(E+B_p\) are bowties. If the center
is different from \(p\), the two points are on distinct legs, and if
the center is \(p\), the other leg lies on \(L\). Each such bowtie
occurs once in these 24 occurrences. Thus there are \(24-E-B_p\)
one-triple blocks with \(p\) in the triple and \(q\) outside. Interchanging
the points gives \(24-E-B_q\) more. Counting all cases yields
\[
 57=1+24+E+(24-E-B_p)+(24-E-B_q)+N+Z_{pq},
 \qquad Z_{pq}=E+B_p+B_q-16-N.
\]

## Consequences of the direction assumption

Assume the claim fails. Whenever a triple \(T\) occurs as a leg centered
at \(c\), every matching pair for \(T\) has direction \(c\).
For a point \(c\) and line \(L\) through it, call a pair in
\(L\setminus\{c\}\) active at \(c\) if together with \(c\) it forms such
a leg. For distinct lines \(L,M\) through \(c\), form a bipartite graph
between their active pairs, joining two pairs if they form a bowtie
block with \(c\). Each vertex has degree two, since its matching pairs
up the four points of the opposite line outside \(c\). Thus each of
the five lines has the same number \(d_c\) of active pairs at \(c\).
For any point \(p\in M\setminus\{c\}\), each vertex on the \(L\) side
has exactly one neighbor containing \(p\). Since each such neighbor
has degree two, \(p\) belongs to \(m_c=d_c/2\) active pairs on \(M\).
In particular \(m_c\) is an integer.

Set \(s=\sum_c m_c\) and \(a_L=\sum_{c\in L}m_c\).
There are \(\binom52\cdot 2d_c=40m_c\) bowties centered at \(c\).
Consequently \(40s=y=504+z\), so \(13\le s\le16\). For any point
\(p\ne c\) there are \(8m_c\) bowties centered at \(c\) through \(p\),
by counting the active pairs on \(cp\) containing \(p\). Thus
\[
 Z_p=40m_p+8(s-m_p)-120.
\]
For \(L=pq\), we have \(B_p=8m_p\) and \(B_q=8m_q\).
Each \(c\) off \(L\) contributes exactly \(m_c\) to \(E\). Each active
pair on \(cp\) containing \(p\) has exactly one neighbor on \(cq\)
containing \(q\). Hence \(E=s-a_L\), giving
\[
 0\le Z_{pq}=s-a_L+8(m_p+m_q)-16-N.
\]

Since \(s\le16\), at least five points have \(m_p=0\). Take two of
them, \(p,q\). The inequality forces \(s=16\) and \(a_L=0\). All five
points of \(L\) therefore have \(Z_p=8\), so at most 40 of the 5-arc
blocks meet \(L\). Every 5-arc whose hyperoval meets \(L\) still
contains at least one of its two points on \(L\). Therefore the remaining
5-arc blocks must use the 48 hyperovals disjoint from \(L\), at most
one block per hyperoval. Thus \(z\le40+48=88\), contradicting
\(z=40\cdot16-504=136\).
