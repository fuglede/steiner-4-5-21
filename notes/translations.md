# Complete binary translation orbits on sixteen points

Choose **any** 16 points $U$ of an $S(4,5,21)$ and label them by
$G=\mathbb F_2^4$ in any order. For a block $B$ contained in $U$, call
its orbit complete if $B+t$ is a block for every $t\in G$.

**Theorem.** At most **nine** orbits are complete. Thus at least 112
of the blocks contained in $U$ have a translate that is missing.
The degree test below excludes all but one choice of ten complete
orbits up to a change of basis. Its representatives are

```text
0358  0562  0634  112c  1246  281a  5092  5c08  848a  b410
```

Here each hexadecimal number is a mask with bit $i$ representing
the vector with binary expansion $i$. A second test excludes this choice by
comparing the blocks through three points at a time. Both tests allow
arbitrary blocks in incomplete orbits and assume no automorphism of
the design.

There is also a sharp result for packings alone. The maximum size of
a translation-invariant family of five-sets on $G$ with no repeated
quadruple is **240**. There are 16 classes attaining this size up to
linear changes of coordinates. None admits even one additional
five-set, including additions that break the symmetry.

## Orbits and compatibility

Each five-set has 16 translates. Translating by the sum of its elements
gives the unique representative of sum zero. Of the 273 representatives,
105 contain zero. In such a representative the four other points
sum to zero and form an affine plane. Its stabilizing translations
give repetitions of that quadruple, so these orbits cannot be complete.

The remaining 168 representatives are circuits. Each four points
of such a five-set form a basis, since any dependence would imply
a zero-sum singleton or pair, possibly by taking the complement.
Also the ten sums of pairs are distinct and avoid the circuit.
A quadruple in the circuit sums to the omitted point. Sums of
quadruples are translation invariant, and each quadruple has trivial
translation stabilizer since its sum is nonzero. Thus these 16
translates cover 80 distinct quadruples.

A representative is **available** after selecting some complete
orbits if its translates collectively cover no quadruple already used.
If unavailable, even a single block of that orbit would repeat a
quadruple, since the used quadruples are translation invariant.
The checker computes compatibility by generating the actual quadruples.

## Enumeration under changes of basis

Order the circuits by increasing mask. Generate increasing compatible
lists, retaining the lexicographically least list under $\mathrm{GL}(4,2)$.
Every prefix of a least list is itself least, since a smaller image of
a prefix would give a smaller image of the whole list after sorting.

Every circuit can be sent to the first, and the stabilizer of the first
induces all 120 permutations of its five points. The resulting
$168\cdot120=20160$ maps exhaust the group. For lists of length at
least three, choose the preimage of the first entry and any unordered
pair of other entries. The checker tabulates the least possible
image of this pair under the 120 choices. A pair smaller than entries
two and three rules out the list. In a tie, sort the images of the
remaining entries and compare the tails. Any smaller image of the
whole list would be detected by using the preimages of its first
three entries. Each stabilizing map is counted once by the same test.

| Complete orbits | Classes of compatible lists | Labelled families |
|---:|---:|---:|
| 15 | 16 | 266,112 |
| 10 | 720,945 | 14,523,738,768 |

The labelled counts sum 20160 divided by the stabilizer order over
the classes. All 16 classes in the first row have empty available set.
This proves the assertion about packings alone.

## Degree bounds on any sixteen points

Write $A$ for the five omitted points. Let $d(S)$ count blocks in $U$
containing $S$. The replication numbers in the proposed design are
$1197,285,57,9,1$ for sizes zero through four. Inclusion-exclusion
over $A$ gives the following bounds.

| Size of $S$ | Lower | Upper | Reason |
|---:|---:|---:|---|
| 0 | 256 | 257 | $257-\mathbf1_{A\text{ is a block}}$ |
| 1 | 80 | 81 | $80$ plus the number of blocks using the point and four of $A$ |
| 2 | 20 | 22 | $22$ minus the number using the pair and three of $A$ |
| 3 | 4 | 6 | $4$ plus the number using the triple and two of $A$ |
| 4 | 0 | 1 | Packing |

For a point at most one such four-subset of $A$ occurs. For a pair,
the triples of $A$ meet in at most one point, so their complementary
pairs are disjoint. For a triple, the pairs of $A$ are disjoint.

For each ten-orbit list except the displayed case, start with the
160 prescribed blocks. Give every five-set in an available orbit
its own bit. For each $S$ of size at most four, subtract the number
of prescribed blocks containing $S$ from both bounds. Constrain the
sum of the bits containing $S$ to the resulting interval.

A row with $m$ bits and interval $[l,h]$ permits at most $m-l$ zeros
and $h$ ones. Each assignment decrements its corresponding counter.
A negative counter rejects the branch and a zero counter forces all
remaining bits in the row. When some lower bound is unmet the checker
takes a free bit in such a row and tries both values. When all lower
bounds hold, the remaining bits can all be zero. All **720,944** tested
classes fail.

The excepted list has 21 available orbits, 11 of which are circuits.
For each of those 11, replacing the first entry of the list by the
new circuit gives a compatible list with fewer than 21 available
orbits. It therefore belongs to one of the excluded classes. Any
eleven complete orbits would give this contradiction after normalizing
ten of them.

## Eliminating the last choice by comparing stars

Call the 160 prescribed blocks $P$. The **star** at $x$ here means
the list of additional blocks in $U$ containing $x$. Translate the
star by $x$ so that its centre becomes zero. This preserves $P$,
so there is a single list of possible stars for every centre.
The stars at different centres can be different after translation.

The [second checker](../scripts/translation_stars.cpp) starts with
the 105 five-sets through zero which share no quadruple with $P$.
Exactly 50 prescribed blocks contain zero. Select 30 or 31 of the
105, enforce the degree bounds on all pairs and triples through
zero after counting $P$, and forbid two selections sharing four
points. In the enumeration a tight upper bound drops all remaining
choices in the row, and a lower bound requiring all remaining choices
selects them. The two branches on a free bit are exhaustive.
There are 1,768,866 stars of size 30 and 558,265 of size 31.

For a star $s$ write $s[a]$ for the blocks in $s$ containing $a$.
Let $R_a$ translate a list of blocks by $a$. Two proposed stars
$s,t$ at distinct points whose sum is $a$
must satisfy

$$
   t[a]=R_a(s[a]).
$$

The checker encodes these projections by small integers and tabulates
$R_a$ on them directly. The projections have at most 38 available
blocks each. Delete any $s$ for which some nonzero $a$ has no
compatible $t$ in the list. Repeating to stability leaves 1,679,784
stars.

For a fixed $c\ne0$, consider $s,t$ at $0,c$ satisfying the displayed
condition with $a=c$. At each third point $a\notin\{0,c\}$ there
must be a star $u$ in the current list with

$$
    R_a(u[a])=s[a],\qquad R_{a+c}(u[a+c])=t[a+c].
$$

For each $a$, tabulate the pairs of projections on the left as $u$
ranges over the list. Retain $s$ if some single $t$ passes the lookup
for every $a$. The same pair also supports $t$ by translating the
three centres by $c$. The choices of $u$ can depend on $a$, and need
not agree with one another. Each pass preserves every star of any
solution, since the argument can start at any centre.

| $c$ used in successive passes | Stars remaining |
|---:|---:|
| 1 | 494,245 |
| 3 | 171,305 |
| 4 | 59,810 |
| 10 | 15,006 |
| 12 | 1,666 |
| 1 | 25 |
| 3 | 0 |

Thus the exceptional list is also impossible. This excludes every
choice of ten complete orbits and hence any larger number.

## Reproduction

Run [translations.cpp](../scripts/translations.cpp) and
[translation_stars.cpp](../scripts/translation_stars.cpp) from the project root.
OpenMP is optional.

```sh
c++ -std=c++20 -O3 -march=native -fopenmp scripts/translations.cpp -o /tmp/check-translations
OMP_NUM_THREADS=5 /tmp/check-translations
c++ -std=c++20 -O3 -march=native scripts/translation_stars.cpp -o /tmp/check-translation-stars
/tmp/check-translation-stars
```

The degree check first accepts the [zero-sum packing](residues.md)
on the 16 nonzero labels modulo 17 as a positive control for these
bounds. The first ten-orbit test visits 3,171,140 nodes across all tested
classes, with at most 635,082 in a single tree.
