# An exact reduction for a partition into 11 and 10 points

Write the point set as a disjoint union of $X$ of size 11 and $Y$ of size
10. This partition is arbitrary. Let $b(S)$ count blocks contained in $S$.
A block of type $i+j$ contains $i$ points in $X$ and $j$ in $Y$.

## The two internal packings

The numbers of blocks through a fixed set of size $i=0,1,2,3,4$ are
$1197,285,57,9,1$, by counting quadruples containing that set.
Inclusion-exclusion gives

$$
 b(X)=1197-10(285)+45(57)-120(9)+210-b(Y)=42-b(Y).
$$

In particular no 11-set can carry an $S(4,5,11)$, which would need
66 blocks. Write $h=b(Y)$. The counts for the six types follow by
counting successively the quadruples of each type.

| type | 5+0 | 4+1 | 3+2 | 2+3 | 1+4 | 0+5 |
|---|---:|---:|---:|---:|---:|---:|
| blocks | $42-h$ | $120+5h$ | $585-10h$ | $240+10h$ | $210-5h$ | $h$ |

The [third moment argument](moments.md) shows that we can choose
$h\le 13$ and simultaneously require that $X$ contain a ten-set
with at least 17 blocks.

## Construction criterion

Choose two families of internal blocks with the indicated sizes, with
no repeated quadruple. On each side call the quadruples left uncovered
by its own internal blocks the *leave*.

1. Colour every quadruple in each leave by a point of the opposite
   side. Require distinct colours for quadruples sharing a triple.
   Adjoining the colours gives all blocks of types $4+1$ and $1+4$.
2. For each triple $T$ on either side take a perfect matching of the
   opposite points that did not appear as colours of leave quadruples
   containing $T$. Each edge $e$ gives the block $T\cup e$. These
   matchings all have even ground set size. If $T$ belongs to $d$
   internal blocks, the ground set size is $2+2d$ for $T\subset X$
   and $4+2d$ for $T\subset Y$. Indeed, exactly $2d$ possible fourth
   points on its own side are covered internally.
3. For each pair $e$ of $X$ and each pair $f$ of $Y$, count occurrences
   of $f$ in the matchings for triples containing $e$, and occurrences
   of $e$ in the matchings for triples containing $f$. Require that the
   sum is exactly one.

These conditions are necessary and sufficient. The two leaves account
for every internal quadruple exactly once. For a quadruple consisting of
a triple and one opposite point, that point is either used once as a
colour at the triple or paired once at the triple. The remaining
quadruples are precisely the pair unions tested in step 3. Conversely,
the unique completions in any design recover all the choices.

## A local constraint when $h=0$

Write $d_X(S)$ for the number of internal $X$ blocks through $S$.
Each $x\in X$ must be used as a colour on exactly $d_X(\{x\})$
quadruples of $Y$. This follows by inclusion-exclusion on $X$ minus $x$
in the blocks containing $x$, since $285-10(57)+45(9)-120=0$.
Similarly, each pair $e$ of $X$ must occur in $12-d_X(e)$ matchings
at triples of $Y$, since $57-9(9)+36=12$.

Each triple of $Y$ misses exactly four colours. Its matching thus has
just three choices before imposing step 3. For each pair $f$ of $Y$,
the eight such matchings at the triples containing $f$ must give 16
distinct edges of the complete graph on $X$. The remaining 39 edges
must decompose into 13 triangles, one for each triple on $X$ that
uses $f$ in its matching. The triangle decompositions for different
$f$ must still satisfy step 2 simultaneously.
