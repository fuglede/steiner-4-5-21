# A projective quadruple system can occur at most once

The star at $p$ consists of the blocks through $p$ with $p$ removed.
It is a Steiner quadruple system on the other 20 points.
Consider the following particular quadruple system $Q$.

Take the projective line $\mathbb F_{19}\cup\{\infty\}$ and the group
$G=\mathrm{PSL}_2(19)$ acting by fractional linear maps.
These are the maps with nonzero square determinant.
Take the orbit of $\{0,1,2,6\}$ under $G$ as $Q$.

**Result.** At most one point of an $S(4,5,21)$ can have a star
isomorphic to $Q$. If such a point exists, the full automorphism
group is trivial or cyclic of order five, and the 912 blocks away
from this point have prescribed counts in four orbits below.
This leaves open the existence of even one such star.

All small computations can be checked by running
[`python3 scripts/projective_star.py`](../scripts/projective_star.py).
The script generates the group, the systems and the orbit counts from
the field operations.

## Rigidity of the triple system

The 3,420 elements of $G$ give five orbits on quadruples.
We list each by the last element of its representative $\{0,1,2,z\}$.

| $z$ | 3 | 4 | 6 | 7 | 15 |
|---|---:|---:|---:|---:|---:|
| Orbit size | 1,710 | 1,710 | 285 | 855 | 285 |

The two orbits of size 285 each cover every triple once, checked
directly. The permutation $x\mapsto -x$ interchanges these two
systems. The group is transitive on the points by translations and
$x\mapsto -1/x$.

Let $T$ be the triple system on $\mathbb F_{19}$ obtained by deriving
$Q$ at infinity. **Every automorphism of $T$ extends to $Q$ fixing
infinity.** Indeed the affine maps $x\mapsto ax+b$ with $a$ a
nonzero square form a group of order 171 acting transitively on the
171 unordered pairs. For each pair difference exactly one of its two
signs is a square, since $-1$ is a nonsquare. It suffices to check
that the setwise stabilizer of $\{0,1\}$ in $\operatorname{Aut}(T)$
is trivial.

For this check, try the two orders of $0,1$ as their images and
the 17 possibilities for the image of 2. Once two points have images,
the unique third point on their triple has a forced image.
Propagating this rule gives a contradiction in 33 cases, and the
identity on all 19 points in the remaining case.

## Why two stars are impossible

Suppose distinct $p,q$ have stars isomorphic to $Q$. Label each
star by the projective line, taking the other distinguished point to
infinity. On the common 19 points, the two labellings give the same
triple system, since its triples come from the blocks through both
$p$ and $q$. The change of labels is an automorphism of $T$. By
rigidity it extends to an automorphism of $Q$ fixing infinity.

It follows that the stars agree on **all** quadruples avoiding
$p,q$. There are $285-57=228$ such quadruples of the first star.
Each would have both $p$ and $q$ as completions.

## The block counts away from the point

In the chosen labelling, any block away from $p$ must avoid all
quadruples of $Q$. Just four of the six $G$-orbits of five-sets
pass this test. Each row gives the counts of faces in the indicated
quadruple orbits for any one member of the row.

| Representative | Orbit size | 3 | 4 | 7 | 15 |
|---|---:|---:|---:|---:|---:|
| $0,1,2,3,4$ | 3,420 | 2 | 3 | 0 | 0 |
| $0,1,2,3,9$ | 684 | 5 | 0 | 0 | 0 |
| $0,1,2,3,10$ | 3,420 | 2 | 1 | 1 | 1 |
| $0,1,2,3,11$ | 3,420 | 1 | 2 | 2 | 0 |

Weight the rows by the numbers of selected blocks. The column sums
must be $1710,1710,855,285$. Solving from the last column backwards
gives **285, 57, 285, 285** selected blocks respectively. This count
uses no symmetry of the extension.

## Automorphisms of a possible extension

Every automorphism fixes $p$ by uniqueness. Moreover,
$\operatorname{Aut}(Q)=G$ since a point stabilizer has order at most
171 by the rigidity calculation and $20\cdot171=3420$. Thus the
four rows of the table are preserved.

An involution of $G$ fixes no point of the projective line, since
a point stabilizer has odd order. It could not preserve the odd number
of selected five-sets in the first row, as it cannot fix a five-set
setwise. An element of order three cannot fix $p$ by the
[order-three argument](order-six.md#common-restrictions).
The [automorphism group bound](../README.md) gives order at most seven.
Since seven does not divide 3,420, the only possibilities are one
and five.
