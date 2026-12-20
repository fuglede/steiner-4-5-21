# A fixed-sum packing on sixteen points forces asymmetry

Suppose a solution has a subset $U$ of 16 points with distinct labels
in $\mathbb F_{17}$ such that all five-sets of $U$ with a prescribed
sum are blocks. Then

* $U$ is the **unique** such subset, even allowing other labellings
  and target sums.
* The full automorphism group of the solution is **trivial**.

The [one-point extension test](residues.md) now excludes the packing
entirely. The independent reductions here use overlap and symmetry
instead and may be useful for other packings.

## How many blocks are prescribed?

Translate the labels to put the target sum at zero, using invertibility
of 5. Write $a$ for the omitted label and $A$ for the five points
outside $U$. On all 17 labels there are 364 zero-sum five-sets,
with 108 through zero by direct counting and 107 through each other
point by scaling. Thus we prescribe 256 blocks if $a=0$ and 257
otherwise. By inclusion-exclusion $b(U)=257-b(A)$.

In the 256-block case no further block $S$ can lie in $U$. If its
sum is $s\ne0$, for each $x\in S$ the zero-sum completion $x-s$ of
$S\setminus\{x\}$ must lie in $S$ or be zero. Otherwise the quadruple
is repeated. Repeated subtraction of $s$ cycles through the field,
so $S$ must be the initial segment $s,2s,3s,4s,5s$ of the nonzero
multiples. Their sum $15s$ differs from $s$. Thus the packing is
exact in both cases, and $A$ is a block exactly when $a=0$.

## Overlapping copies

The following two facts hold for every eleven-set $J$ of field labels.

1. The incidence vectors of zero-sum five-sets in $J$ have rank 10
   over $\mathbb F_{17}$.
2. Every field label outside $J$ forms a zero-sum five-set with four
   labels in $J$.

The [overlap checker](../scripts/residue_overlap.py) verifies both
by taking the least representative under scaling, giving 777 cases.
The one-dimensional nullspace in the first assertion contains the
vector of labels itself.

Two copies on $U,U'$ share at least eleven points. On any eleven of
these, both labellings, normalized to sum zero, give the same blocks.
Thus the labellings differ by a scalar on these points. Scale to make
them agree. They agree on the entire intersection by the second fact
and uniqueness of completions. Also **no** label can occur both in
$U\setminus U'$ and in $U'\setminus U$, since it would complete
the same quadruple twice. Consequently the labels are injective on
the union. If the subsets are distinct their union has size 17.

Let $a,b$ now denote the two labels outside the intersection in
this union. Every block avoiding at least one of them is prescribed
by the two copies. There must be 364 blocks on the union by the
[four-point deletion count](four-deletions.md). Thus the number of
blocks through $\{a,b\}$ equals that for the zero-sum packing on
17 labels. Leaving this packing unchanged fails the binary rank test.

For completeness consider possible changes to blocks through the pair.
Write $T$ for a triple on the other 15 labels. A new block
$T\cup\{a,b\}$ requires

$$
 -\sum_{t\in T}t-x\in T\cup\{a,b\}
 \qquad(x=a,b).
$$

Otherwise the unchanged zero-sum block completing $T\cup\{x\}$
conflicts. The checker uses the following steps.

1. Take each of the nine pair representatives under scaling. Choose
   subsets of eligible new triples, forbidding two that share a pair.
   An old triple sharing a pair with a new one must be removed. Stop a
   branch if the forced removals exceed the maximum possible additions.
2. Enumerate all remaining removals to keep the size constant.
   This gives just 15 nonempty changes across the nine cases.
3. By inclusion-exclusion on the four deleted points, each point
   degree in the 17-set is 107 or 108 and each pair degree is 26 or 27.
   Indeed the four deleted points have a unique completion and at most
   one of their triples can form a block with any given pair.
   Just two changes pass these tests. Both have rank 559 modulo 3 in
   the [deletion test](four-deletions.md), exceeding 557.

This proves uniqueness. Run `python3 scripts/residue_overlap.py`.

## Consequences for automorphisms

Every automorphism now preserves $U$ and acts on it by scaling, by
the same rigidity argument. This action is faithful. A permutation
fixing all of $U$ fixes at least 16 points and cannot be a nonidentity
automorphism by the [fixed-point bound](dihedral.md). If the omitted
label is nonzero only the identity scaling preserves $U$. If it is
zero every nontrivial subgroup of the multiplicative group of order
16 contains negation, its unique element of order two.

We are left to exclude an involution acting as negation on $U$.
The five other points form a block $A$. By the
[involution argument](dihedral.md) either one or three of them are
fixed. Denote the points by $17,\ldots,21$, with the fixed ones first
and the rest swapped in consecutive pairs.

## The involution check

For $S\subseteq U$ write $d(S)$ for its degree in the prescribed
packing. A mixed block has two, three or four points in $U$ since
$A$ is a block. For a pair $E\subset U$ or triple $T\subset U$
let $r(S)$ count mixed blocks whose intersection with $U$ is exactly
$S$. Inclusion-exclusion gives

$$
 d(E)=57-5\cdot9+10-r(E)=22-r(E),\qquad
 d(T)=9-5+r(T)=4+r(T).
$$

For three fixed points we may normalize two blocks. The invariant
quadruple $\{1,16,20,21\}$ must be completed by a fixed point, say
17. Also $\{1,16,17,18,19\}$ is forced by the invariant quadruple
of its first four points. We have $d(\{1,2,16\})=5$, so one mixed
block uses that triple and two points of $A$. Its pair in $A$ must
avoid the pairs in the two blocks just found, leaving exactly the
four choices in $\{18,19\}\times\{20,21\}$. Independent swaps of
these two pairs allow the choice $\{18,20\}$.

The [C++ checker](../scripts/residue_involution.cpp) takes one item
per orbit of uncovered quadruples. It adds an item for every orbit
of $E$ or $T$ with $r=1$, to be covered by the corresponding mixed
block orbit. Neither an odd triple nor a pair with $r=1$ is fixed
by negation on $U$ (opposite pairs have $r=2$). It discards options
with $r=0$, repeated quadruples or violations of the normalizations.
A block and its image can share a quadruple only if distinct blocks
meet in four points or if the block is fixed. The former is discarded,
and the latter contributes just once to each item it covers.

Any extension with this involution must give an exact cover. For
each uncovered item the code tries every remaining option for it,
rejecting a branch when some item has no option. It prefers forced
choices and then uses the number of options and past conflicts to
choose the next item.

| Fixed points | Items | Options | Branch points | Covers |
|---:|---:|---:|---:|---:|
| 1 | 2,548 | 3,148 | 353 | 0 |
| 3 | 2,556 | 3,165 | 20,098 | 0 |

This finishes the asymmetry proof. Run from the project root with

```sh
c++ -std=c++20 -O3 scripts/residue_involution.cpp -o /tmp/check-involution
/tmp/check-involution
```
