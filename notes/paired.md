# An obstruction to constructing the design from ten pairs

Take a point $p$ and split the remaining 20 points into pairs
$P_0,\ldots,P_9$. The **support** of a set is the set of pair labels
it meets. Call a set transverse if it avoids $p$ and takes at most one
point per pair.

**Result.** No solution has all three properties below, even allowing any
choice of its transverse five-point blocks.

1. All 45 sets $\{p\}\cup P_i\cup P_j$ for $i\ne j$ are blocks.
2. The remaining blocks through $p$ have just 30 distinct supports.
3. For each $i$, the blocks containing $P_i$ but avoiding $p$ have
   just 12 distinct supports.

The last two numbers are the respective minima given property 1.
The argument restricts a possible construction by doubling labels.
It does not assume the simultaneous swap of all pairs is an automorphism,
and does not exclude arbitrary designs with property 1 alone.

## What equality forces

By property 1, all other blocks through $p$ are $p$ plus a transverse
four-set. There are $285-45=240$ of these. For any one support at most
eight choices are possible, because choosing three of the points fixes
the fourth. With 30 supports we attain eight on each. All eight choices
on every triple of labels in such a support therefore occur. The 30
supports form a Steiner quadruple system $A$ on the ten labels.

Similarly, each $P_i$ lies in $57-9=48$ blocks avoiding $p$, each
consisting of $P_i$ and a transverse triple outside that pair. A block
with two complete pairs would duplicate a quadruple from property 1.
At most four choices are possible on each triple of labels, since
two points together with $P_i$ determine the block. Under property 3
there are four on each. Removing label $i$ from the 12 supports thus
gives a Steiner triple system on the other nine labels. Write $D_i$
for the 12 four-element supports, **including** label $i$.

Give the two points in each pair bits 0 and 1. An eight-word family
on four labels as above is a parity class. Indeed it is the graph of
a function of three bits that changes whenever any one input bit is
flipped. The same proof applies to the four-word families on three
labels.

On a four-label set $Q$, a member of $A$ accounts for eight transverse
quadruples by prescribing the parity of all four bits. A member of
$D_i$ accounts for eight by prescribing the parity on $Q$ minus $i$,
leaving the bit at $i$ free. No two prescriptions are possible on the
same $Q$. Distinct nonzero binary linear forms are independent, so
any two prescribed parity classes would intersect. Consequently all
eleven families $A,D_0,\ldots,D_9$ are pairwise disjoint.

Call their union $O$. Let $x_S$ be the number of transverse blocks
on five labels $S$. We have

$$
 \sum_{S\supset Q} x_S =
 \begin{cases}
 8 & Q\in O,\\
 16 & Q\notin O.
 \end{cases} \tag{1}
$$

## Two bounds that remove the sign choices

For each split of the ten labels into two five-sets $S,\bar S$, write
$L(S)$ for the number of members of $O$ internal to either side.
The number of members of $A$ in $S$ equals the number in $\bar S$.
This follows by counting the members of $A$ disjoint from $S$ via
inclusion-exclusion, using $30-5(12)+10(4)-10=0$.

Put $p$ with the pairs in $S$. By the [partition identity](split.md),
the two parts together contain 42 blocks. Ten of them come from
property 1. Each internal support of $D_i$ contributes four. Each
internal support of $A$ contributes eight on the side with $p$ and
zero on the other, hence four on average. Therefore

$$
 x_S+x_{\bar S}=32-4L(S). \tag{2}
$$

This rules out $L(S)>8$ even at an intermediate stage, since appending
families only increases $L$.

For $Q\in O$ let $R_Q$ be $Q$ for a member of $A$ and $Q\setminus\{i\}$
for a member of $D_i$. Each transverse block on $S$ must have the
opposite parity to the one already prescribed at every $Q\subset S$
in $O$. Let $c_S$ count the five-bit words with **even** parity on
each such $R_Q$. Then $x_S\le c_S$, since the actual equations
are either inconsistent or have a solution set that is a translate
of the homogeneous one. From (2) we get

$$
 x_S\ge \max(0,32-4L(S)-c_{\bar S}).
$$

For every surviving tuple the sum of these lower bounds at some
four-set $Q$ exceeds the right hand side of (1). Thus no choice of
the parity classes or of the remaining blocks can work.

## Reproducing the finite check

Run [paired.cpp](../scripts/paired.cpp) from the project root using a
C++20 compiler.

```sh
c++ -std=c++20 -O3 scripts/paired.cpp -o /tmp/check-paired
/tmp/check-paired
```

The check takes a few seconds on a typical desktop. It generates all
data from scratch. Its enumeration works as follows.

* Pick the first uncovered pair on nine labels and branch on every
  triple covering it without repetition. This generates 840 triple
  systems. The same method with uncovered triples enumerates the
  three extensions of the first triple system to a quadruple system
  on ten labels, with the extra point labelled 0.
* By permuting labels 1 through 9, check that the first triple system
  reaches all 840, and that its stabilizer reaches all three extensions.
  This justifies fixing $A$ even with label 0 distinguished.
* For each $i$ there are 192 possible $D_i$ disjoint from $A$. The
  144 permutations preserving $A$ and fixing 0 give two orbits for
  $D_0$. Fix one representative at a time. No further symmetry
  assumptions are made.
* Add one $D_i$ at a time. Remove intersecting options from later
  domains and prune by (2) on all 126 splits. This leaves 18 complete
  tuples, counted after the stated normalization. For each, the
  checker tests all 32 words per five-set for the homogeneous bound
  and sums the resulting lower bounds in (1). Zero tuples remain.
