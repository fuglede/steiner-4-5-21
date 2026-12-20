# Does an S(4,5,21) exist?

The question asks for a collection of five-element subsets of a 21-element
set in which each four-element subset lies in exactly one member. Such a
collection would contain 1,197 blocks. No automorphism is required.

**Status.** The arguments here give partial results. Neither a construction
nor an unrestricted impossibility proof has been obtained.

## Findings

* [Projective plane](plane.md). If a solution contains the lines of
  PG(2,4), some collinear triple must use a mixture of directions in
  its matching, including a direction in the triple. This excludes
  using affine involutions for all the matchings.
* [Balanced partitions](split.md). An equivalent construction by colouring
  uncovered quadruples and matching the remaining points at each triple.
* [Dihedral group of order 10](dihedral.md). This action forces an
  independent ten-set and one of nine internal packings on its complement.
  The small finite check is in [dihedral.py](dihedral.py).

## Background

* [Östergård and Pottonen, There exists no Steiner system S(4,5,17)](https://doi.org/10.1016/j.jcta.2008.04.005)
* [Kolotoğlu and Magliveras, On the Possible Automorphism Groups of a Steiner Quintuple System of Order 21](https://doi.org/10.1002/jcd.21370)
* [Kiermaier, Krčadinac and Wassermann, Steiner 3-designs as extensions](https://doi.org/10.1007/s10623-026-01888-w)
