# The Klein four group forces one derived quadruple system

**Result.** Suppose an $S(4,5,21)$ admits the Klein four group $G$.
There is one common fixed point $p$ and five regular orbits of size four.
Up to relabelling that normalizes $G$, the 285 blocks through $p$ are
uniquely determined. A short enumeration gives an explicit representative
below. The extension to the other 912 blocks is unresolved.

## The action

Every involution fixes one or three points by the
[fixed point argument](dihedral.md#fixed-points). Since all nontrivial
orbits of $G$ are even, the number of common fixed points is one or
three. Three would leave 18 points in regular orbits. Indeed, any orbit
of size two would contribute two additional fixed points to one
involution. Thus there is just one common fixed point $p$.

Each involution fixes at most one two-point orbit pointwise. Since the
number of two-point orbits is even, it is zero or two. Suppose there
are two. Take one such orbit $P$ and let $g$ be the involution fixing
it pointwise. Another involution $h$ fixes only $p$. For a point $x$
in a regular orbit, the invariant quadruple $P\cup\{x,hx\}$ must be
completed by $p$. But the quadruple $\{p,y,x,gx\}$ with $y\in P$
is invariant under $g$, and the only possible fixed completion is the
other point of $P$. The blocks so obtained repeat $\{p,x\}\cup P$,
since $gx\ne hx$. This rules out two-point orbits.

## The forced quadruples

Delete $p$ from the blocks through it, giving a Steiner quadruple
system on the 20 remaining points. Identify $G$ with the binary
vectors of length two, writing them as $0,1,2,3$ with addition by
bitwise XOR. Label each of the five regular orbits by $G$, so the
action adds the same vector on every orbit.

For each nonzero $d\in G$, any union of two transpositions of addition
by $d$ must be a quadruple. These give the five whole orbits and,
between any two orbits, $3\cdot2\cdot2=12$ quadruples consisting of two
pairs with equal difference. This accounts for $5+10\cdot12=125$
quadruples, and covers all triples with at least two points in the
same orbit. Hence every other quadruple takes one point from each of
four distinct orbits. Call these quadruples transverse.

## A small classification

The support of a transverse quadruple is its set of four orbit labels.
Represent a transverse quadruple by the word of its point labels,
in order of increasing orbit label. All translates occur together,
so use just the word with first letter zero.

Fix point values on two specified orbits. There are three possible
supports containing the two orbits. The numbers of transverse
quadruples on any two of these supports through the chosen points
sum to four, by varying the point in their third common orbit.
Thus each number is two. On a given support we must therefore have
eight normalized words with the following properties.

* For each pair of positions each difference occurs exactly twice.
* Deleting any one position and normalizing again gives eight distinct
  words of length three. Two supports must give complementary sets of
  eight words on their common positions, out of 16 possible words.

These conditions also suffice. The second condition covers each triple
on three distinct orbits exactly once.

Run `python3 scripts/klein.py`. The [checker](../scripts/klein.py) first
requires the word 0000 on a single support. It chooses an unfilled
difference count and tries each remaining word contributing to it,
excluding repeated projections and overfilled differences. This gives
72 sets. Translating the four columns independently gives all 576
sets, since any word can be moved to 0000. In fact each set is an
affine subspace of dimension three in the six binary coordinates of
the normalized words. This also follows from the computed translation
stabilizer of size eight.

Joining the five supports by the complementary projection rule gives
7,680 labelled systems. The checker verifies that a single one reaches
every other under permutations of the five orbits, independent additions
on them, and a common permutation of the three nonzero vectors. All
these operations normalize $G$. For the representative below it also
expands all 285 quadruples and checks the 1,140 triples directly.

The first column is the omitted orbit, numbered from 0 to 4.

```text
0  0000 0012 0121 0133 0223 0231 0302 0310
1  0020 0033 0100 0113 0221 0232 0301 0312
2  0003 0030 0102 0131 0210 0223 0311 0322
3  0001 0012 0120 0133 0202 0211 0323 0330
4  0021 0032 0101 0112 0220 0233 0300 0313
```

## Counts for the extension

A block avoiding $p$ cannot contain a whole orbit, or two pairs of
the same difference. In particular it cannot use three points from
one orbit and two from another, since the three points realize every
nonzero difference. Each remaining block has four translates, as a
nontrivial translation on these 20 points has no fixed points.

Classify these block orbits by multiplicities of point-orbit labels.

| Multiplicities | Required orbits | Counted by |
|---|---:|---|
| $3,1,1$ | 40 | Each quadruple of type $3,1$ needs one of these blocks. Each block covers two such quadruples. |
| $2,2,1$ | 60 | For each pair of orbits there are 24 quadruples with unequal pair differences. |
| $2,1,1,1$ | 120 | Of 2,880 quadruples of type $2,1,1$, the first two rows cover 480 and 960. Each new block covers three. |
| $1,1,1,1,1$ | 8 | The four counts sum to $912/4=228$. |

Moreover, every union of three regular orbits contains exactly 40
blocks. The complementary nine points contain just 14 blocks, all
through $p$. Inclusion-exclusion gives $1197-9\cdot285+36\cdot57-
84\cdot9+126-14=40$. Each union of four regular orbits contains
256 blocks since its complementary five points form a block.
Thus each four-orbit support has exactly $(256-4\cdot40)/4=24$
block orbits of type $2,1,1,1$.
