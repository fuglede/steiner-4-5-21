# Two reductions for groups of order six

The cyclic and nonabelian groups of order six have different actions
on a putative $S(4,5,21)$. We obtain 28 possible colourings of the
invariant blocks in the cyclic case and 8,703 possible internal
packings on twelve points in the nonabelian case, with the
relabellings specified below. Neither case is excluded.

## Common restrictions

Write $r$ for an automorphism of order three. It fixes zero or three
points by the [fixed point bound](dihedral.md#fixed-points). In fact
it fixes none. If it fixed three, a three-cycle of $r$ together with
one fixed point would be an invariant quadruple. The fifth point would
also have to be fixed. This would pair off the three fixed points,
which is impossible.

Thus $r$ acts on seven triples. Each triple pairs the 18 other points
by the blocks containing it. These pairs must all join different cycles.
Indeed a pair within a cycle and its images would repeat a point.

Let $s$ be an involution. If it fixes three points $F$, the nine
transpositions $P_i$ all give blocks $F\cup P_i$, since any two fixed
points with $P_i$ form an invariant quadruple. Each $P_i\cup P_j$
must be completed by a point of $F$. Colour the edge $ij$ by that
point.

**Parity rule.** Each colour has even degree at every vertex.
To see this, fix $P_i$ and $x\in F$. In the matching of blocks
through $P_i\cup\{x\}$, the other two fixed points form a pair.
Each remaining transposition $P_j$ is either a matched pair of
colour $x$ at $i$, or its points must be matched to the two points
of another transposition. Thus the number of the former is even.

## The cyclic group

Here $s$ commutes with $r$. On a preserved three-cycle it would be
a translation of order dividing two, hence fix the cycle pointwise.
An odd number of the seven cycles must be preserved. Since $s$ fixes
one or three points, it fixes just one cycle pointwise. This is $F$.
The remaining three pairs of cycles give three regular orbits of size
six.

Number both the points of $F$ and the transpositions within each
regular orbit by $\mathbb Z/3$ so $r$ adds one. There are 12 orbits of
edges of the complete graph on the transpositions. The colour of a
representative gives all its translates by adding one to the colour
at each step. The parity rule leaves 8,262 of the $3^{12}$ colourings.
Checking colour zero suffices since the other colours are translates.

We may permute the three regular orbits, translate their indices and
the indices of $F$ independently, and negate all indices simultaneously.
These operations normalize the action. Use translation on $F$ to
fix the first colour at zero. A common shift of all indices preserves
each colouring, so one regular orbit can have shift zero. The 2,754
normalized colourings form 24 classes of size 108, two of size 54,
one of size 36 and one of size 18. This gives the 28 cases.

## The nonabelian group

Here $srs=r^{-1}$. On every preserved cycle $s$ has exactly one fixed
point. If there were just one such cycle $A$, every reflection would
have its only fixed point on $A$ and would interchange the other two
points of $A$. For any $y$ outside $A$, the union of this latter
pair and $\{y,sy\}$ would have to be completed by the fixed point.
Thus $A\cup\{y,sy\}$ is a block. Using $rs$ in place of $s$ gives a
different completion of $A\cup\{y\}$, a contradiction.

So there are three preserved cycles. Write $X$ for their union, a
nine-set, and $Y$ for the remaining twelve points in two regular orbits.
Each reflection fixes a triple $F$ in $X$ and swaps one pair within
each preserved cycle. This forces six internal blocks, three of the
form $F\cup P_i$ and three completing $P_i\cup P_j$. In the latter
case the fifth point must belong to the remaining preserved cycle,
as a whole cycle with two points of a second cycle is impossible.
These six blocks are distinct, and the sets from the three reflections
are disjoint since no block is fixed by $r$.

The resulting 18 blocks are all the internal blocks on $X$. Indeed
their complements in $X$ are quadruples with no triple repeated.
At a point these yield triples on eight points with no repeated pair.
Each of the eight points has degree at most three in the triples, so
there are at most eight triples. Counting incidences on the nine-set
bounds the number of quadruples by $9\cdot8/4=18$.

### Checking the complementary packing

Inclusion-exclusion gives $b(Y)=1197-9\cdot285+36\cdot57-84\cdot9
+126-18=36$. No reflection has a fixed point in $Y$, so all blocks
there have six images. Of the orbits of five-sets in $Y$, 72 avoid
repeated quadruples internally. Choose six such orbits with no
repeated quadruple. On $Y$ use only permutations commuting with the
action. These are determined by the images of one point from each
regular orbit, with the images in different orbits, giving 72 choices.
The permutations can be extended by the identity on $X$.

Keeping the least sorted list of orbit indices gives 8,812 cases.
The checker can discard a prefix when it has a smaller image, since
sorting the image of the whole list could only decrease its initial
entries further. Two additional degree tests apply.

* Every point $y\in Y$ lies in at least
  $285-9\cdot57+36\cdot9-84=12$ internal blocks by
  inclusion-exclusion. The omitted term counts blocks using $y$
  and four points of $X$. This leaves 8,809 cases.
* A pair $P$ interchanged by a reflection lies in $57-9\cdot9+36-m$
  internal blocks, where $m$ counts blocks using $P$ and three points
  of $X$. We have $m\ge4$ by the block $F\cup P$ for that reflection
  and the completions of $P$ with each of the three transpositions
  in $X$. Thus the internal pair degree is at most eight. It suffices
  to check the six transpositions on $Y$ for one reflection since
  all three reflections are conjugate. This leaves 8,703 cases.

Run [the checker](../scripts/order_six.py) with
`python3 scripts/order_six.py` from the repository root.
