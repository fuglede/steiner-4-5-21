# Symmetries after four deletions

**Theorem.** In any solution, the packing induced on **any** 17
points has automorphism group of order dividing 16. Nonidentity
elements fix one, three, five or seven points. This includes
symmetries that do not extend to the full system.

The fixed point bound and the exclusion of every odd prime are
elementary. The last step rules out groups of order 32 by a finite
check. See also the [bounds for 18 and 19 points](restriction-groups.md).

## Setup

Let $U$ be the 17 points, $A$ the other four, and $z$ the unique
point completing $A$ to a block. Use $d(S)$ for the number of blocks
in $U$ containing $S$. We use the [four-deletion counts](four-extension.md).

* $d(z)=108$ and the other points have degree 107, so $z$ is fixed.
* The pairs of degree 26 form a 4-regular graph on $U\setminus\{z\}$
  with $z$ isolated. All other pairs have degree 27.
* For a triple $T$, $5\le d(T)\le7$. There are $d(T)-5$ blocks
  consisting of $T$ and two points of $A$.

Take an automorphism of prime order $p$ of the packing. Write $Y$
for the fixed points, $W=U\setminus Y$, $f=|Y|$, and $b$ for the
number of blocks in $Y$. A quadruple in $Y$ can only be completed in
$Y$ or in $A$, since any completion in $U$ must be fixed. Thus a
triple $T$ in $Y$ lies in $d_Y(T)$ blocks in $Y$ and $d(T)-d_Y(T)$
blocks using a pair in $W$.

## Bounding the fixed set

For $f\ge11$ there are at least $5\binom f3-10b$ blocks with three
fixed and two moving points. For a given moving pair, the triples on
$Y$ used in this way have no repeated pair. Their number is at most
$\lfloor f\lfloor(f-1)/2\rfloor/3\rfloor$ by counting at each vertex.
Using the [upper bounds on $b$](restriction-groups.md) obtained by
complementation gives a contradiction in every row.

| $f$ | Upper bound on $b$ | Lower bound with three fixed points | Upper bound with three fixed points |
|---:|---:|---:|---:|
| 11 | 42 | 405 | 270 |
| 12 | 54 | 560 | 200 |
| 13 | 79 | 640 | 156 |
| 14 | 119 | 630 | 84 |
| 15 | 177 | 505 | 35 |
| 16 | 257 | 230 | 0 |

If $f=5$, $Y$ must be a block. Otherwise the five quadruples have
to use distinct completions in $A$. Similarly, if $f=7$ then $b=3$.
Indeed the pairs complementary to the blocks in $Y$ are disjoint.
If there were at most two such pairs, choose two points outside
all the pairs. The five triples containing
these two points are complements of five quadruples in $Y$ that
pairwise meet in three points. None of the triples contains a
complementary pair, so none of the quadruples is covered in $Y$.
Again five different completions in $A$ are impossible.

## Excluding odd primes

Suppose $p$ is odd. There are at least two fixed points since $p$
divides $17-f$. A fixed point other than $z$ has four neighbours in
the graph of degree-26 pairs. Their number fixed is congruent to
four modulo $p$, and none can be $z$. This rules out $f=2$, and
requires $f\ge6$ for $p\ge5$.

For each fixed triple, its matching on the moving points must pair
whole $p$-cycles with one another. A pair within one cycle would
have translates repeating a point. Hence

$$
 d(T)-d_Y(T)\le p\left\lfloor\frac{17-f}{2p}\right\rfloor
$$

and the difference is a multiple of $p$. With $f\le10$ the only
possibilities left are as follows.

* $(p,f)=(11,6)$ or $(7,10)$. One moving cycle gives $d_Y(T)\ge5$,
  exceeding $\lfloor(f-3)/2\rfloor$.
* $(3,8)$. Then $d_Y(T)\ge2$ for all triples, so $10b\ge112$,
  whereas $b\le8$.
* $(3,5)$. Here $Y$ is a block, so $d_Y(T)=1$ and $d(T)=7$.
  Such a triple cannot contain a degree-26 pair, as seen in the
  [reconstruction proof](four-extension.md). Yet a fixed point other
  than $z$ has at least one fixed neighbour in that graph.
* $(5,7)$. We have $d(T)=5+d_Y(T)$ since $d_Y(T)\le2$. Thus
  $\sum_{T\subset Y,\ |T|=3}(d(T)-5)=10b=30$. Besides these 30
  blocks, $Y\cup A$ contains the three blocks in $Y$, the
  $35-15=20$ completions of the remaining quadruples of $Y$, and
  $A\cup\{z\}$. This exceeds the bound of 42 on eleven points.

This proves the group is a 2-group.

## An involution cannot fix nine points

Assume $f=9$. Put $g$ equal to the number of degree-26 pairs in $Y$,
and $k=\sum_{T\subset Y,\ |T|=3}(d(T)-5)$. Write $b_i$ for the number
of blocks in $U$ with exactly $i$ points in $Y$. We have $g\le16$
by the degree bound and the isolated point. Counting through all
triples, pairs, and points of $Y$ in turn gives

$$
\begin{aligned}
 b_5&=b,\qquad b_4=0,\qquad b_3=420+k-10b,\\
 b_2&=972-g-10b-3b_3=20b-288-g-3k,\\
 b_1&=964-5b-3b_3-2b_2=280-15b+2g+3k,\\
 b_0&=364-\sum_{i=1}^5 b_i=4b-48-k-g.
\end{aligned}
$$

The 70 quadruples of $W$ give $5b_0+b_1\le70$. Together with
$b_0\ge0$ this gives $5b\le30+3g+2k\le8b+g-66$.
Thus $b\ge17$, and $k\le7b-114$.

Let $n_i$ count triples in $Y$ with $d_Y(T)=i$. The only values are
$1,2,3$ since at most four pairs fit into $W$. Two blocks in $Y$
meet in three points exactly when their complementary quadruples
in $Y$ meet in two. In the complementary quadruples, each pair has
degree at most three and the sum of pair degrees is $6b$. Hence

$$
 n_2+3n_3\le6b,\qquad n_2+2n_3=10b-84.
$$

It follows that $n_2\ge18b-252$. At least $n_2-k$ of these triples
have $d(T)=5$, so their matching on $W$ has three pairs. An involution
preserving three pairs fixes one setwise. Thus at least
$11b-138\ge49$ triples use one of the four transpositions. Each
transposition admits at most 12 such triples by the vertex count on
nine points. This contradiction proves $f\le7$. Taking a power of
order two can only enlarge the fixed set, giving the same bound on
every nonidentity element.

## Ruling out order 32

If the group has order at least 32, it has a subgroup of order 32.
On the 16 points other than $z$, every nonidentity element fixes
at most six. Run `python3 scripts/restriction17.py` to check the
following enumeration of such actions and their possible packings.

### Generating the actions

By Sylow conjugacy, use a subgroup of the permutations of the leaves
of a complete binary tree of height four induced by swapping children.
There are $2^{15}$ such permutations, the 2-part of $16!$. Group the
leaves into eight sibling pairs. Permute the pairs by the corresponding
tree group $P$ of order 128, and record the within-pair swaps by an
eight-bit vector indexed by the **destination** pair. Multiplication is
$(g,x)(h,y)=(gh,x+gy)$.

The kernel $K$ on the eight pairs is a binary subspace. Every nonzero
word has weight at least five by the fixed point bound. A subspace of
dimension three would have total weight at least $7\cdot5=35$, whereas
each coordinate contributes at most four. The possible kernel orders
are therefore 1, 2 and 4.

1. Generate subgroups of $P$ up to conjugacy in $P$. From a subgroup
   $H$, adjoin a normalizing element $a$ outside it with $a^2\in H$.
   This covers all cases since every nontrivial 2-group has an index-two
   subgroup. At orders 2, 4, 8, 16, 32 the counts are 10, 37, 59, 43, 19.
2. For each image of order $32/|K|$, try all invariant kernels of the
   right size. Keep the least one under the normalizer of the image
   in $P$. This gives 19, 61 and 12 image-kernel pairs respectively.
3. Follow the stored chain of index-two extensions. Above each element
   of the image there must be a coset of $K$. Try each coset for the
   next generator $a$. Left multiplication then determines the new
   half of the cosets. Check closure under right multiplication by
   that generator, since closure under the previous subgroup follows
   by construction. Discard excess fixed points. Conjugation by a flip
   vector $d$ adds $d+ad$ to the coset of $a$. Use only such conjugations
   preserving every earlier coset, keeping one representative per orbit.
   The checker verifies closure and fixed point counts for every result.

### Generating the packings

The complement of the 16 points is the block $A\cup\{z\}$. First
select orbits of internal five-sets. Then select orbits of quadruples
to be completed by $z$. Here are the degree bounds for the two stages.
In the second row $d_0$ is the degree in the first stage.

| Stage | Size | Point | Pair $e$ | Triple $T$ |
|---|---:|---:|---|---|
| Internal five-sets | 256 | 80 | 20 to 22 | 4 to 6 |
| Quadruples for $z$ | 108 | 27 | $\max(5,26-d_0(e))$ to $27-d_0(e)$ | $\max(0,5-d_0(T))$ to 1 |

The first row follows from the [sixteen-point counts](sixteen-sums.md).
The second imposes the degrees in $U$, using that $z$ is isolated in
the graph of deficient pairs. No quadruple may be repeated.

The [checker](../scripts/restriction17.py) keeps a degree constraint
for one representative of each orbit. It removes choices exceeding
upper bounds or repeating a face, and rejects a row whose remaining
contributions cannot reach the lower bound. If a column is required
to reach that bound it can be forced. Otherwise the two branches
include and exclude a single column.

| Kernel order | Actions | First-stage packings | Both stages | Leave colourings |
|---:|---:|---:|---:|---:|
| 1 | 10 | 0 | 0 | 0 |
| 2 | 128 | 48 | 16 | 0 |
| 4 | 2 | 0 | 0 | 0 |

These are counts under the specified reductions. Isomorphic packings
may be counted more than once. The sixteen remaining cases have binary
leave nullities 19, 21, 23 and 25, four of each. None has even the
first-stage colouring of the [extension test](four-extension.md).
The colouring is allowed to break all symmetries of the packing.
