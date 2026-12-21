# A rank test after deleting four points

Let $U$ be **any** 17 points of a solution, and $A$ the other four.
Write $d(S)$ for the number of blocks wholly in $U$ containing
$S\subseteq U$. The packing on $U$ has

$$
 1197-4\cdot285+6\cdot57-4\cdot9+1=364
$$

blocks by inclusion-exclusion. Its leave $\mathcal Q$ consists of
the $\binom{17}4-5\cdot364=560$ uncovered quadruples in $U$.

Construct a matrix $M$ with columns indexed by $\mathcal Q$.
The row at a set $S$ indicates the members of $\mathcal Q$ containing
$S$. Use the following rows.

* Every singleton in $U$.
* Every pair $E\subset U$ with $d(E)=27$.
* Every triple $T\subset U$ with $d(T)=5$.

**Necessary condition.** Over every field, the rank of $M$ is at
most 557. More precisely, the kernel contains three independent
vectors each supported on exactly 280 columns.
The [exact extension test](four-extension.md) uses the binary kernel
and a second matrix to reconstruct the missing blocks.

## Proof

Colour a leave quadruple by the point of $A$ that completes it.
Let $v_a$ indicate the class of colour $a$. Each class has
$285-3\cdot57+3\cdot9-1=140$ members by inclusion-exclusion.
We claim that $M v_a$ is independent of $a$.

1. For a point $x\in U$, its row counts among the class $a$ exactly
   $57-3\cdot9+3-\mathbf1_{A\cup\{x\}\text{ is a block}}$ members.
   Count blocks through $x,a$ avoiding the other three points of $A$.
2. For a pair $E\subset U$, inclusion-exclusion gives $d(E)=
   57-4\cdot9+6-r_E$, where $r_E$ counts blocks containing $E$
   and three points of $A$. Thus a pair row has $r_E=0$. Counting
   blocks through $E\cup\{a\}$ avoiding the other three points
   of $A$ gives $9-3=6$ for each colour.
3. For a triple $T\subset U$, likewise $d(T)=9-4+r_T$, where
   $r_T$ counts blocks consisting of $T$ and two points of $A$.
   At a triple row $r_T=0$. The completion of $T\cup\{a\}$ is
   therefore in $U$, giving exactly one quadruple of colour $a$.

Fix a colour $b$. The three differences $v_a-v_b$ with $a\ne b$
are in the kernel. Their independence and support sizes follow
from the disjoint nonempty classes, including in characteristic two.

## The zero-sum construction fails

Label $U$ bijectively by $\mathbb F_{17}$. Take as blocks all
five-sets in $U$ whose labels sum to a prescribed constant. Translation
of all labels changes this constant by an arbitrary amount, since
5 is invertible. Thus it suffices to take sum zero. This gives
$\binom{17}5/17=364$ blocks, and no repeated quadruple because
each quadruple determines its fifth label. So even asking for this
packing as a subfamily forces it to be the entire packing on $U$.

For these blocks there are 448 triple rows, 104 pair rows and
17 singleton rows. Exact Gaussian elimination over $\mathbb F_2$
gives rank **558**, contradicting the necessary condition.
Run [four_deletions.py](../scripts/four_deletions.py) with
`python3 scripts/four_deletions.py` from the repository root.
It constructs the blocks and the matrix directly, using bitwise XOR
for row addition.

This excludes every labelling and every constant on 17 points.
A [prescribed sum on 16 points](residues.md) is also impossible by a one-point extension test.

The [abelian group argument](constant-sums.md) uses this last test
to exclude every nonconstant labelling of the 17 points with equal
block sums, including repeated labels.
