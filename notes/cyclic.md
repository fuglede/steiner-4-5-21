# No cyclic group of order 10 can act on a solution

**Theorem.** An $S(4,5,21)$ cannot admit an automorphism of order 10.
The proof is computer-assisted. A partition into two regular orbits
and one fixed point gives 3,939 cases. An extension on one side of
the partition must leave graphs with simultaneous triangle
decompositions. All 882,344 partial extensions fail this test.

Suppose an $S(4,5,21)$ admits an automorphism of order 10. Its order-five
subgroup has a unique fixed point $*$, and exactly two of its four
five-cycles are blocks. Also, its involution has one or three fixed
points. See the [fixed point argument](dihedral.md#fixed-points),
which applies to the individual automorphisms.

The involution fixes $*$ and commutes with the order-five subgroup.
On any preserved five-cycle it would be a translation, hence trivial
there, giving too many fixed points. So it exchanges the two cycles
which are blocks, and exchanges the two others. Label the first two
together by $X$ and the others by $Y$. Each is a regular orbit of
the cyclic group, so label each by $\mathbb Z/10$ with the generator
adding one on both sides. The even and odd residues on $X$ form the
two blocks just identified.

## A partition with few internal choices

Every union of two of the ten transpositions of the involution must
be completed by $*$, since the fifth point must be fixed. This forces
45 blocks. Ten have all four finite points in $X$ and ten have all
four in $Y$.
Together with the two blocks on $X$ these are all the blocks in
orbits of length less than ten. Indeed a shorter orbit has a stabilizer
containing the involution or the order-five subgroup.

First complete the blocks through $*$, obtaining a Steiner quadruple
system on $X\cup Y$ by removing $*$. This requires
$(285-45)/10=24$ more orbits. Let $t$ of them have their four
finite points in $X$ and $u$ in $Y$. Write $a,b$ for the numbers
of extra orbits of blocks contained entirely in $X,Y$, respectively,
excluding the two forced blocks on $X$.

Apply the [partition identity](split.md) twice, putting $*$ on
one side and then the other. The result is

$$
  (2+10a+10+10t)+10b = 42, \qquad
  (2+10a)+(10b+10+10u) = 42.
$$

Thus $t=u$ and $a+b=3-t$. We can cover all possibilities by just
the following choices of a side $D$ and the number $h$ of extra
internal orbits there.

* Take $D=Y$ with $h=b$ equal to zero or one.
* If $b\ge2$, take $D=X$ with $h=a\le 1-t$.

The second check can allow any number of extra orbits on the other
side, so these checks may overlap. The important feature is that
**only one side needs to be fixed**, and on that side at most
one orbit needs to be chosen.

## Relabelling the choices

Index the orbits of blocks and quadruples by their least bit masks.
Use the 40 permutations given by

$$
 X_i\mapsto X_{mi},\qquad Y_i\mapsto Y_{mi+c},
 \qquad m\in\{1,3,7,9\},\quad c\in\mathbb Z/10 .
$$

They normalize the cyclic group and preserve the forced family.
Keep the lexicographically least list of the 24 orbit indices under
these permutations. For a retained list, use its stabilizer to reduce
the choice of an extra internal orbit on $D$ in the same way. All
later choices are unrestricted by these permutations.

The orbit check finds 9,150 quadruple systems at $*$, giving 253
representatives. All have $t=0$ or $1$. After including the choice
of side and internal blocks there are 3,939 cases.

## Extending one side

Now fix all blocks through $*$ and all blocks on $D$. Retain the
two initially forced blocks even when $D=Y$. Put $E=(X\cup Y)\setminus D$.
Use three successive exact cover problems on orbits. In each problem,
forbid **any** repeated quadruple, including repetitions among the
quadruples outside the current requirements.

1. Cover the remaining quadruples containing at least three points of
   $D$. Each new block has four or three points in $D$. Equivalently,
   colour the uncovered quadruples of $D$ by points of $E$. At each
   triple of $D$, match the points of $E$ still unaccounted for in
   quadruples containing that triple.
2. Cover the remaining unions of a pair of $D$ and a pair of $E$.
   Each new block must have exactly two points in $D$. For any
   fixed pair in $D$ draw a graph on $E$ with the remaining pairs as
   edges. Each chosen block covers the three edges of a triangle in
   that graph. Require these triangle decompositions simultaneously,
   still forbidding collisions on quadruples with one point in $D$.
3. If any choices remain, cover all other quadruples using blocks
   with at most one point of $D$.

A design necessarily supplies an answer at each stage. The first
two stages exploit the same colouring and matching description as
the [unrestricted partition](split.md), now with the blocks through
one point already known.

## Reproducing the check

From the repository root, run

```sh
c++ -std=c++20 -O3 -march=native -fopenmp scripts/cyclic_cover.cpp -o /tmp/check-cyclic
OMP_NUM_THREADS=6 /tmp/check-cyclic
```

The [program](../scripts/cyclic_cover.cpp) uses no external data.
OpenMP is optional. Two optional command-line arguments restrict the
check to a half-open interval of case indices starting at zero.

There are 603 quadruple orbits. For a block orbit of length $k$, the
program retains the orbit precisely when its blocks contain $5k$
distinct quadruples. This leaves 1,959 usable block orbits. They
each cover whole quadruple orbits exactly once.
Removing choices conflicting with the forced blocks and disallowing
any further short orbits leaves 1,789 orbits.

The recursion picks an uncovered required column and tries every
available row covering it. The generic version, `Cover`, stores a
bit for each candidate row. The first extension stage, `Half`,
instead stores the available choices separately at each required
column, with a marker bit indicating that the column is still
required. Each selected row clears the markers for the columns it
covers and deletes every row with a common quadruple at all of its
occurrences. Thus the zero word means the requirement has been
satisfied, and a word containing just the marker signals failure.
The program checks that all option lists fit their allocated width.

Run `/tmp/check-cyclic --compare` for a short test. In one case from
each category it solves the first stage using both routines and checks
the individual quadruples in the generic routine's answers.

## Results

The columns after the case count give the total numbers of answers
at the three successive stages. A partial answer in one case is counted
separately from one in any other case.

| $t$ | $D$ | $h$ | Cases | First side | Triangles | Designs |
|---:|:---:|---:|---:|---:|---:|---:|
| 0 | X | 0 | 51 | 204 | 0 | 0 |
| 0 | X | 1 | 411 | 243175 | 0 | 0 |
| 0 | Y | 0 | 51 | 72 | 0 | 0 |
| 0 | Y | 1 | 599 | 315693 | 0 | 0 |
| 1 | X | 0 | 202 | 30727 | 0 | 0 |
| 1 | Y | 0 | 202 | 9551 | 0 | 0 |
| 1 | Y | 1 | 2423 | 282922 | 0 | 0 |
| | | **Total** | **3939** | **882344** | **0** | **0** |

This proves the theorem. A group of order ten has a normal subgroup
of order five and an involution acting on it trivially or by inversion.
Thus this theorem and the [dihedral exclusion](dihedral.md) exhaust
the groups of that order. By the
[order restriction of Kolotoğlu and Magliveras](https://doi.org/10.1002/jcd.21370),
the full group of any solution therefore has order in
$\{1,2,3,4,5,6,7\}$.
