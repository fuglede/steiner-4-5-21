# Does an S(4,5,21) exist?

The question asks for a collection of five-element subsets of a 21-element
set in which each four-element subset lies in exactly one member. Such a
collection would contain 1,197 blocks. No automorphism is required.

**Status.** The unrestricted existence question remains open.
Two computer-assisted proofs exclude [cyclic](notes/cyclic.md) and
[dihedral](notes/dihedral.md) groups of order 10. Together with the
[order bound of Kolotoğlu and Magliveras](https://doi.org/10.1002/jcd.21370),
this gives **at most seven automorphisms** for any solution.

[![Two order-ten exclusions leave nine possible automorphism groups, including the trivial group. Both outcomes remain open.](notes/figures/cases.svg)](notes/overview.md)

[Explore the proof dependencies and open cases](notes/overview.md).
The group split covers every possibility. The constructions and
local tests below can overlap.

## Project guide

* [lean/](lean/) contains the [formal challenge](lean/Challenge.lean).
  Its two alternative targets still use `sorry`. The top-level
  `Challenge.lean` links to the same file.
* [notes/](notes/) contains the mathematical arguments below.
* [scripts/](scripts/) contains small reproducible checks using the Python
  standard library and C++20.

## Unrestricted results

* [Balanced partitions](notes/split.md). An equivalent construction by
  colouring uncovered quadruples and matching the remaining points at
  each triple.
* [Third moments](notes/moments.md). Two disjoint ten-sets must exist
  with at most 13 and at least 17 blocks respectively.
* [Derived pair graphs](notes/pair-graph.md). A bound on triangles and
  complete components in every derived quadruple system.
* [Signs of the derived systems](notes/star-signs.md). Both signs occur
  for quadruple systems of order 20. Among the 21 stars of a solution
  the number with negative sign must be even.
* [Ranks of the stars](notes/star-ranks.md). At most one star splits
  into two tens with even intersections. The [classification after
  two deletions](notes/star-overlap.md) forces at least 20 stars to
  retain binary rank 17 after at least **186 of 190** pair deletions each.
  Three of the four nonsplit types with more exceptions force a
  trivial automorphism group.
* [Seven-sets](notes/seven-sets.md). An elementary colouring argument
  forces at least 1,602 seven-sets containing exactly two blocks.
* [Four-block inequalities](notes/four-blocks.md). A sum of squares and
  an integer inequality raise that minimum to 13,857.
* [Overlapping nine-sets](notes/nine-sets.md). Integer weights on small
  packings raise the minimum to **19,302**. At most **9,526** seven-sets
  contain three blocks and at least **10,994** contain none.
* [Disjoint blocks](notes/matchings.md). Either four disjoint blocks
  exist or there are at least **21,468** triples of splittings of a
  ten-set into blocks, counted over all ten-sets. Every incidence forest
  extends to a spanning incidence tree in an odd number of ways.
* [Common triples](notes/pair-overlap.md). If the triple systems at
  any two disjoint point pairs share at most seven triples, there are
  at least **1,365** four-block matchings. Without such a matching,
  at least seven choices of pairs have eight or more common triples.
* [Deleting three points](notes/three-deletions.md). An exact extension
  criterion for an 18-point packing uses degree bounds and two binary
  vectors. The checker can reconstruct all remaining blocks.
* [Symmetries of restrictions](notes/restriction-groups.md). The packing's
  group order divides **8** after two deletions and **16** after
  [four](notes/restriction17.md). After three deletions it divides
  [72](notes/restriction18.md) and is [at most **9**, except for two
  regular abelian actions of order **18**](notes/terminal-triples.md).
  This includes symmetries that do not extend.
* [Deleting four points](notes/four-deletions.md). Every induced packing
  on 17 points must pass a rank test over every field. This rules out
  taking all five-sets of a fixed sum modulo 17.
* [Exact reconstruction from 17 points](notes/four-extension.md).
  Two binary matrices test whether a packing extends. At least **105**
  deletions in any solution would let us solve the second stage by
  elimination, and at least **1,575** force it once the colouring is fixed.
* [Equal sums on seventeen points](notes/constant-sums.md). In any
  abelian group, equal sums on the internal blocks force all point
  labels to be equal, even when repeated labels are allowed.
* [Equal sums on sixteen points](notes/sixteen-sums.md). The label
  differences generate a cyclic group of order at most four. The
  possible nonconstant multiplicities are **8+8**, **6+5+5** and
  **4+4+4+4**.
* [Binary translations](notes/translations.md). For any labelling of
  16 points by $\mathbb F_2^4$, at most **nine** complete translation
  orbits of blocks occur. A consistency test on triples of points
  excludes the last ten-orbit case.
* [Five-block counts](notes/five-blocks.md). A positive integer solution
  satisfies all 142,379 local extension equations through five blocks.
  This shows why these counting equations alone cannot rule out a design.

## Restrictions on possible constructions

* [Block sums modulo 21](notes/modular-sums.md). For every labelling,
  at most **597** blocks have the same sum and at least eight different
  sums occur. A fixed-sum packing would need at least 372 replacements.
* [Deleting two points from a 23-point system](notes/delete-two.md).
  Starting with a derived design from any of the projective
  $S(5,6,24)$ systems, one must replace at least **315** of the
  1,071 blocks left on 21 points.
* [Projective quadruple system](notes/projective-star.md). At most one
  point can have the specified star on the projective line over
  $\mathbb F_{19}$. Its presence forces the full group to have order
  one or five.
* [Projective plane](notes/plane.md). If a solution contains the lines of
  PG(2,4), some collinear triple must use a mixture of directions in
  its matching, including a direction in the triple. This excludes
  using affine involutions for all the matchings.
* [Dihedral group of order 10](notes/dihedral.md). This action forces an
  independent ten-set and one of nine internal packings on its complement.
  A finite check of two overlapping extension problems excludes all nine.
* [Cyclic group of order 10](notes/cyclic.md). The action forces a partition
  into two regular orbits and one point. Of 882,344 partial extensions on
  one side, none permits the required triangle decompositions.
* [Cyclic orders two and four](notes/antipodal.md). A parity test
  on the 60 free orbits of the central star excludes one choice in
  every pair obtained by an eight-point switch for order four. A
  related test for involutions with one fixed point also uses ten
  derived triple systems.
* [Signed transversal covers](notes/signed-transversals.md). An extra
  congruence modulo four completes the test for integer coefficients
  of either sign. Ten of 18 central stars with a prescribed cyclic
  action on 20 points fail even for its half-turn.
* [Klein four group](notes/klein.md). This action forces a unique
  quadruple system at the common fixed point, up to relabelling. The
  remaining 912 blocks must satisfy fixed counts on each support.
* [Groups of order six](notes/order-six.md). Parity leaves 28 possible
  colourings of the invariant blocks for a cyclic action. A nonabelian
  action forces 18 blocks on nine points and one of 8,703 packings on
  the other twelve.
* [Order seven](notes/order-seven.md). Each of the three cycles must
  contain the fifth point of some block whose other four points lie
  in a single different cycle. This rules out one of 26 distributions
  of these blocks.
* [Doubling ten labels](notes/paired.md). The minimal-support construction
  from one quadruple system and ten triple systems is impossible, even
  with arbitrary choices of the remaining transverse blocks.
* [Sixteen residues](notes/residues.md). A one-point extension test
  excludes **every** fixed-sum packing on 16 distinct residues modulo
  17. This strengthens the earlier [asymmetry result](notes/residue-symmetry.md).

## Checks

From the repository root, with Lean 4.16, Python 3.9 or later and a C++20 compiler, run

```sh
lean lean/Challenge.lean
python3 scripts/moments.py
python3 scripts/dihedral.py
python3 scripts/klein.py
python3 scripts/antipodal.py
python3 scripts/signed_transversals.py
python3 scripts/order_six.py
python3 scripts/projective_star.py
python3 scripts/star_signs.py
python3 scripts/star_overlap.py
python3 scripts/seven_sets.py
python3 scripts/block_moments.py
python3 scripts/matchings.py
python3 scripts/pair_overlap.py
python3 scripts/three_deletions.py
python3 scripts/restriction_groups.py
c++ -std=c++20 -O3 scripts/restriction18.cpp -o /tmp/check-restriction18
/tmp/check-restriction18 > /tmp/restriction18.txt
python3 scripts/restriction18.py /tmp/restriction18.txt
python3 scripts/terminal_triples.py
python3 scripts/twelve_points.py
python3 scripts/four_deletions.py
python3 scripts/four_extension.py
python3 scripts/restriction17.py
python3 scripts/constant_sums.py
python3 scripts/sixteen_sums.py
python3 scripts/residue_overlap.py
c++ -std=c++20 -O3 scripts/nine_sets.cpp -o /tmp/check-nine
/tmp/check-nine
c++ -std=c++20 -O3 -march=native -fopenmp scripts/modular_sums.cpp -o /tmp/check-sums
OMP_NUM_THREADS=5 /tmp/check-sums
c++ -std=c++20 -O3 scripts/delete_two.cpp -o /tmp/check-delete-two
/tmp/check-delete-two
c++ -std=c++20 -O3 -march=native scripts/dihedral_cover.cpp -o /tmp/check-dihedral
/tmp/check-dihedral
c++ -std=c++20 -O3 -march=native -fopenmp scripts/cyclic_cover.cpp -o /tmp/check-cyclic
/tmp/check-cyclic --compare
OMP_NUM_THREADS=6 /tmp/check-cyclic
c++ -std=c++20 -O3 -march=native -fopenmp scripts/order_seven.cpp -o /tmp/check-seven
/tmp/check-seven --compare
OMP_NUM_THREADS=5 /tmp/check-seven
c++ -std=c++20 -O3 scripts/paired.cpp -o /tmp/check-paired
/tmp/check-paired
c++ -std=c++20 -O3 scripts/residue_extension.cpp -o /tmp/check-extension
/tmp/check-extension
c++ -std=c++20 -O3 -march=native -fopenmp scripts/translations.cpp -o /tmp/check-translations
OMP_NUM_THREADS=5 /tmp/check-translations
c++ -std=c++20 -O3 -march=native scripts/translation_stars.cpp -o /tmp/check-translation-stars
/tmp/check-translation-stars
c++ -std=c++20 -O3 scripts/residue_involution.cpp -o /tmp/check-involution
/tmp/check-involution
c++ -std=c++20 -O3 scripts/five_blocks.cpp -o /tmp/check-five
/tmp/check-five
```

The Lean command checks the statement and warns about both admitted targets.
The Python scripts check the moment arithmetic, the dihedral reduction,
the local colouring inequalities, the four-block certificates, the
extension and symmetry tests, and the rank and overlap calculations.
The C++ checks certify the nine-set inequalities, the bounds on block sums
and the bound on deleting two points, rule out both groups of
order 10, constrain the order-seven action, verify the obstruction to
doubling ten labels, exclude the sixteen-residue constructions,
bound complete translation orbits
and reconstruct the five-block counts. For the cyclic order-ten and
order-seven checks, `--compare` runs a short cross-check. The full
order-ten run took about five minutes on six threads. Omit `-fopenmp`
for serial execution.

## Background

* [Östergård and Pottonen, There exists no Steiner system S(4,5,17)](https://doi.org/10.1016/j.jcta.2008.04.005)
* [Kolotoğlu and Magliveras, On the Possible Automorphism Groups of a Steiner Quintuple System of Order 21](https://doi.org/10.1002/jcd.21370)
* [Kiermaier, Krčadinac and Wassermann, Steiner 3-designs as extensions](https://doi.org/10.1007/s10623-026-01888-w)
