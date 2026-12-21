# Four types of stars with frequent rank drops

Delete two points of a Steiner quadruple system of order 20 and keep
only internal quadruples. Call the pair **exceptional** if the binary
point versus quadruple incidence matrix on the remaining 18 points
has rank below 17. Equivalently, a nonconstant binary labelling sums
to zero on every remaining quadruple.

**Theorem.** A nonsplit quadruple system of order 20 with at least
five exceptional pairs has **six or ten**. Up to isomorphism there
are three such systems with six pairs and one with ten. The table
distinguishes them by the number of triangles in their
[pair graph](pair-graph.md).

| Triangles | Exceptional pairs | Group order | Involutions | Point orbit sizes |
|---:|---:|---:|---:|---|
| 1,064 | 6 | 96 | 39 | 8, 12 |
| 1,160 | 6 | 32 | 23 | 4, 8, 8 |
| 1,224 | 6 | 32 | 23 | 4, 8, 8 |
| 1,320 | 10 | 2,880 | 151 | 20 |

**At most one** star in an $S(4,5,21)$ can have five or more
exceptional pairs, including split stars, where all 190 pairs are
exceptional. Hence at least 20 stars have rank 17 after at least
186 of the pair deletions each. If any of the first three systems
occurs, the full design is asymmetric.

## Comparing different deletions

Use the [star rank results](star-ranks.md). In a nonsplit system
exceptional pairs are disjoint. After deleting such a pair $e$ the
remaining points split uniquely into two nines $X,Y$, up to exchanging
them. The restriction admits a split extension by adding one point
to each side. In particular the pure quadruples on each nine are
obtained by deleting one point of an order-ten quadruple system.
The nine pairs completing $e$ match $X$ to $Y$.

Compare the partitions for two exceptional pairs $e,f$ on their
common 16 points. They can coincide up to complement. Otherwise they
form four cells of size four, by the same calculation as on 17 points
in the [rank argument](star-ranks.md#binary-partitions-on-seventeen-points-of-a-quadruple-system).
Indeed the three nonconstant labellings, including the sum, each have
both parts of size at most ten. The three upper bounds from that
argument must sum to at least
$285-4\cdot57+6\cdot9-4=107$. Only sizes $4,4,4,4$ pass.
The checker verifies both small tables. For a cell of size seven
the bound of seven follows by taking complementary triples with no
pair repeated.

In either case $f$ joins $X$ to $Y$. In the four-cell case this is
immediate. In the coincident case take a pair completing $f$ and
avoiding $e$. Its endpoints have different labels in the partition
for $f$, hence also in the partition for $e$. The quadruple consisting
of this pair with $f$ proves the claim.

### Small facts on ten points

The [generator](../scripts/star_ranks.py) verifies the following
facts. With a deleted point distinguished, the order-ten quadruple
system is unique. The group fixing this point has order 144.
Deleting any further point $u$ from the nine leaves a unique
nonconstant binary partition up to complement. Its two classes are
quadruples, denoted together by $T_u$. For $u\ne v$, the partitions
$T_u,T_v$ are different even up to complement on their seven common
points.

For verification, enumerate the 840 triple systems on nine points.
Extend the first to a quadruple system by covering the remaining
triples, in three ways. Both enumerations branch on the first
uncovered subset. Among the $9!$ permutations, 432 preserve the
first triple system and 144 preserve the first extension as well.
Thus the two orbit sizes are 840 and three respectively. Testing
all binary labellings on each eight-set gives the facts on $T_u$.

### Why the four-cell case suffices

Suppose there are at least five exceptional pairs. If all partitions
coincide on their overlaps, orient the binary labels to agree with
one fixed partition on each overlap. On every other overlap the
orientations agree too, since the intersection of any three domains
is nonempty. They define one labelling on all 20 points. Each
quadruple avoids at least one of the five disjoint pairs, so has
sum zero. This would split the system.

Thus some two partitions differ. In fact **every** two differ.
If some agree and others differ, there are three pairs $e,f,g$
such that $f,g$ agree on their overlap and at least one differs from
$e$. They must both differ from $e$. Otherwise the partitions for
$e$ and the differing pair would agree up to complement after
removing just two points from their four cells of size four.
In $X$ from the deletion of $e$, write $u,v$ for the endpoints of
$f,g$ there. The partitions for $f,g$ on $X$ minus their respective
endpoints are $T_u,T_v$, as both are nonconstant there. These cannot
agree on the remaining seven points.

## Generating the 18-point restrictions

Distinguish $e$ and mark four further exceptional pairs $(u_i,v_i)$
in $X\times Y$. Identify each nine with the same model on labels
0 through 8. The 144 permutations on each side give 21 orbits of
ordered lists of four distinct labels. Identifying simultaneous
reorderings of the two lists leaves 26 cases.

The pure quadruples on each nine are known. Encode the mixed ones
by a $36\times36$ binary matrix with rows indexed by pairs in $X$
and columns by pairs in $Y$. Each row must be a matching of four
pairs in $Y$. Indeed in the split extension it is a perfect matching
on ten points. The omitted vertex gets paired with the tenth point,
so incident rows must miss different vertices. The same requirements
hold for columns.

If a row and column both avoid a marked pair $(u_i,v_i)$, a one is
allowed only when the row has the same binary sum in $T_{u_i}$ as
the column in $T_{v_i}$. This follows by applying the labelling after
that deletion to the mixed quadruple. The condition is independent
of both orientations of the binary partitions.

Generate the 945 matchings on nine points with one vertex missed.
Filter the row and column lists by the allowed cells. When a cell
is fixed from one side, impose that value on the other side. When
a missed vertex is fixed, disallow it on incident rows or columns.
After propagation branch on a shortest undecided list. This yields
17 packings on 18 points, from three of the 26 cases.

## Recovering the two points

The leave triples on 18 points contain every pair zero or twice.
Those occurring zero times form the matching completing $e$. Join
leave triples sharing a pair. Colour them by which endpoint of $e$
completes them. The proper two-colourings are exactly the ways to
recover a quadruple system, by the same coverage argument as for
[two deletions of the proposed design](restriction-groups.md#nineteen-surviving-points).

A reference colouring is parity of the number of points of $Y$ in
the triple, from the split extension. The checker verifies this
colouring and tries either orientation of each connected component,
fixing the first to remove the exchange of the two endpoints.
The unchanged colouring is split and can be dropped.

For each marked pair the labelling must induce the two prescribed
partitions on the remaining eights, and give the endpoints of $e$
opposite bits. Fix the bit at one endpoint to remove complementation.
Try all four possible orientations on the eights, discarding one as
soon as a quadruple avoiding that marked pair has odd sum in it.

The result is 17 systems, counting the marked and normalized choices.
The checker verifies the 1,140 triples individually, computes the
binary rank, tests all 190 deletions, and counts triangles by summing
the numbers of edges among the neighbours of each pair and dividing
by three.

| Triangles | Systems before isomorphism reduction |
|---:|---:|
| 1,064 | 2 |
| 1,160 | 6 |
| 1,224 | 6 |
| 1,320 | 3 |

## Isomorphism, overlap and symmetry

The [overlap checker](../scripts/star_overlap.py) distinguishes a
point in a quadruple system. Deriving at that point gives a triple
system on 19 points, leaving 228 quadruples away from the point.
To find every isomorphism of two such triple systems the checker
tries images of new points and forces the images of third points
on all pairs already mapped. As a filter, each pair has an invariant
list of alternating cycle lengths. In the triple system remove the
pair and its third point. The triples through each endpoint separately
pair up the remaining 16 points, giving the two matchings.

An isomorphism of the triple systems extends to the rooted quadruple
systems exactly when all 228 remaining quadruples agree. Testing one
root against all possible images shows that each row of the table
is a single isomorphism class. Testing roots within each representative
gives nine rooted types altogether. The same computations give the
group orders and point orbits.

For two distinct stars of an $S(4,5,21)$, root each at the other
centre. The triple systems on
the common 19 points agree, and **none** of the 228 quadruples can
agree, since their completions are different. Over the nine rooted
types, taking each unordered pair of types including repetitions, the
checker tests 2,196 triple-system isomorphisms. The minimum overlap
is **183**. Also every triple system derived from these four systems
has binary rank 19, whereas those from a split system have rank 18
by the [rank argument](star-ranks.md). Thus no two of the indicated
stars can coexist, including the case of two split stars dealt with
there.

An automorphism must fix the centre of any such star, so an element
of order three is impossible. In each of the first three rows the
only other prime dividing the group order is two. An involution
must fix either two further points or none by the
[fixed point bound](dihedral.md#fixed-points). In the latter case
every union of two transpositions is an invariant quadruple whose
only possible completion is the centre. The checker tests both
possibilities on every involution and finds none eligible in the
first three rows and just one in the last.

## Reproduction

Run the following command at the project root. It runs both checks.

~~~sh
python3 scripts/star_overlap.py
~~~

For just the enumeration and the rank tests, run
`python3 scripts/star_ranks.py`. No catalogue is used.
