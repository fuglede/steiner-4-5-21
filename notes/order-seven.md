# A restriction on automorphisms of order seven

**Proposition.** Suppose a Steiner system $S(4,5,21)$ admits an automorphism of
order seven. Its points fall into three cycles of length seven. For **each**
cycle $B$, some block has one point in $B$ and its four remaining points
together in another cycle.

The proof below uses a finite computation. It rules out one of 26 possible
distributions of the blocks of type $4+1$ up to permutation of the cycles.
In particular, it leaves the order-seven question open.

## Counting on cycles

If there are at least four fixed points, each four of them force a fixed
fifth point. Their induced system would have order 7 or 14. In the first
case the pair degree would be $10/3$, in the second the triple degree
would be $11/2$. Thus the action has three cycles, denoted by $A,B,C$.
Label each by $\mathbb Z/7$ so the generator adds one.

All block and quadruple orbits have size seven. A single cycle contains
no block, since the complements of any internal blocks would have to be
disjoint pairs. We count blocks and quadruples in **orbits** below.
A tag from $A$ to $B$ consists of a block orbit of type $4A+B$. Each
cycle sends five tags, one for each orbit of its four-subsets.

Write $\alpha_{AB}$ for the number of tags from $A$ to $B$,
$i_A=\alpha_{BA}+\alpha_{CA}$, and use the following notation.

| Type | Number of block orbits |
|---|---|
| $3A+2B$ | $x_{AB}$ |
| $3A+B+C$ | $z_A$ |
| $2A+2B+C$ | $r_{AB}=r_{BA}$ |

For a union $U$ of two cycles, inclusion-exclusion on the other cycle
gives $1197-7\cdot285+21\cdot57-35\cdot9+35=119$ internal blocks, hence
17 orbits. Counting the 63 quadruple orbits of type $2A+2B$ now gives

$$
x_{AB}+x_{BA}=17-\alpha_{AB}-\alpha_{BA},\qquad
r_{AB}=63-3(x_{AB}+x_{BA}).
$$

Counting $2A+B+C$ and $3A+B$ gives
$3z_A+2(r_{AB}+r_{AC})=147$ and $4\alpha_{AB}+2x_{AB}+z_A=35$.
Solving gives

$$
z_A=23-2i_A,\qquad x_{AB}=6+i_A-2\alpha_{AB}.
$$

The 26 distributions can be counted by taking triples
$(\alpha_{AB},\alpha_{BC},\alpha_{CA})\in\{0,\ldots,5\}^3$, keeping only
nonnegative counts for all types, and identifying cyclic rotations and
$(a,b,c)\mapsto(5-c,5-b,5-a)$.

## The exceptional distribution

Suppose $i_B=0$. Both $A$ and $C$ send all their tags to each other.
The formulas for $x_{BA},x_{BC}$ force $B$ to send three tags to one cycle
and two to the other. Name the first cycle $A$. The resulting counts are

| $X,Y$ | $\alpha_{XY}$ | $\alpha_{YX}$ | $x_{XY}$ | $x_{YX}$ | $r_{XY}$ |
|---|---:|---:|---:|---:|---:|
| $A,B$ | 0 | 3 | 14 | 0 | 21 |
| $C,B$ | 0 | 2 | 13 | 2 | 18 |
| $A,C$ | 5 | 5 | 4 | 3 | 42 |

The values of $(z_A,z_B,z_C)$ are $(7,23,9)$.

Two local counts are useful throughout. Here degrees count actual
blocks in $U$, where $U$ is the union of two cycles and $W$ the third.
For a pair $E$ and triple $T$ in $U$, let $k_E$ and $k_T$ count blocks
formed by completing them entirely in $W$. Inclusion-exclusion gives

$$
d_U(E)=57-7\cdot9+21-k_E=15-k_E,\qquad
d_U(T)=9-7+k_T=2+k_T.
$$

Thus $8\le d_U(E)\le15$ and $2\le d_U(T)\le5$. Indeed the triples
completing $E$ form a partial Steiner triple system on seven points, and
the pairs completing $T$ form a matching. Whenever $k_E$ is known we use
the equality as well.

## Building the three internal packings

The [checker](../scripts/order_seven.cpp) records a pair of distance
$d=1,2,3$ as $(u,u+d)$. A triple or quadruple has a unique translation
to a representative in the following lists, with strings denoting sets.

* Triples use $012,013,014,015,024$.
* Quadruples use $0123,0124,0125,0134,0135$.

For a fixed triple of shape $T$ in $X$, the seven possible fourth points
in $Y$ are recorded by their offsets from the triple representative.
For a two-cycle packing we track which of these offsets are used, which
$2X+2Y$ quadruples are covered, and the pair and triple degrees. A
$2X+2Y$ orbit is determined by the two distances and the difference
between the pair starts. There are $3\cdot3\cdot7=63$ such cells.

For each direction first choose the tags with distinct covered
quadruples, setting the first tag offset to zero when there is a tag.
We retain one assignment of the $B$ to $A$ tags under simultaneous
multiplication by a unit followed by this normalization. Independent
origins for the cycles allow two relative shifts to be fixed globally.
The remaining two shifts $s,t$ are restored below.

* For a triple in $B$, let $a$ be the number of its four tags going to
  $A$. There are no $3B+2A$ blocks, so $7-a$ offsets in $A$ must go into
  $3B+A+C$ blocks. On the $C$ side this leaves $(3+a)-(7-a)=2(a-2)$
  offsets for the $3B+2C$ blocks. In particular $a\ge2$ for every
  triple. Recording the three $B$ to $A$ tag shapes as a mask, with bit
  zero for $0123$, leaves masks 7 and 25 under multiplication. The code
  iterates all masks of weight three.
* For each triple in $A$, four offsets in $C$ are used by tags. There are
  three left, so a $3A+2C$ block can occur at most once per shape. It
  occurs at four shapes. The remaining counts of $3A+B+C$ blocks are
  $3,1,1,1,1$ in some order. For $C$ the same argument gives
  $3,3,1,1,1$. These counts must agree on both sides of the respective
  triple. Enumerating all choices of pairs among the three offsets gives
  1,116 halves from $A$ and 1,209 from $C$.
* To get the 14 or 13 orbits of type $3X+2B$, for $X=A,C$, fix the
  $B$ pair at $(0,d)$ in turn for each distance. Choose triples of $X$
  without repeating a pair or a $3X+B$ orbit. Combining the three lists
  with disjoint covered offsets gives 16,947 choices for $A$ and
  412,419 for $C$ before filtering by the other halves.

Join opposite directions on each pair of cycles, rejecting repeated cells
and imposing the degree bounds. For $AC$, add $s$ to the $C$ labels of
the $C$ to $A$ half. The pair degree in $AC$ is 15 on $A$ pairs and
determines the number of $3B+2C$ orbits at each $C$ distance. There are
54,564 choices of the two halves and $s$ after these tests. Likewise a
$B$ pair degree in $AB$ determines the number of $3C+2B$ orbits at that
distance. These counts must agree when the three packings are joined.

## Joining by the two small sets of triangles

Call a $3X+B+Y$ orbit a triangle based in $X$, for $\{X,Y\}=\{A,C\}$.
For each triple shape it matches the unused offsets in $B$ bijectively
to those in $Y$. There are at most $3!=6$ choices for all triangles
based in $A$, and at most $(3!)^2=36$ for $C$. Discard any choice
repeating a $2X+B+Y$ orbit.

For each offset $b-y$ the number of triangles based in $X$ using that
offset must equal $15-d_{BY}(\{b,y\})$ by the pair identity. Record the
seven counts as a vector. Write $R,Z$ for the vectors from the triangles
based in $A,C$, computed with each half in its original coordinates.
Write $P,Q$ for the required vectors from $AB,CB$ respectively.
In the $CB$ packing add $t$ to all $C$ labels. If $\rho_j$ adds $j$
to each offset index, the two equalities become

$$
R=\rho_{-t}Q,\qquad P=\rho_{s-t}Z.
$$

Indeed $C$-based triangles have their $B$ offsets reduced by $t$ and
their $A$ offsets reduced by $s$. This is where the two relative shifts
enter. The vectors $P,Z$ have sum nine, so each has a unique minimal
cyclic rotation. If the respective minimizing shifts are $j_P,j_Z$,
we must have $t=s+j_P-j_Z$. Comparing rotated vectors via a hash table
avoids looping over all pairs. The code checks both original equations
on each hit. Counts fit in three bits, since triangles with the same
offset give a partial triple system.

## The last obstruction

Each of the 42 missing $2A+2C$ cells must take one $B$ label. Fix an $A$
pair at $(0,d)$ and index the 49 quadruples $2A+B+C$ by row $b$ and
column $c$. Mark the entries already used by the $A$ triangles. Do the
same with $C$ pairs, now using columns in $A$.

A missing cell with pairs $(0,d)$ and $(x,x+e)$ assigned label $b$
occupies two entries in each of two boards.

* On the $A$ board of distance $d$ it uses row $b$ and columns $x,x+e$.
* On the $C$ board of distance $e$ it uses row $b-x$ and columns
  $-x,d-x$.

No entry may be used twice. The number of assignments in any row of an
$A$ board is exactly $d_{AB}(\{0_A,d_A,b_B\})-2$, by the triple identity.
The $C$ boards have the analogous requirements. Branch on a cell with
fewest remaining labels and try every available row. A zero quota or
an occupied entry disallows a choice. Even these necessary conditions
alone give the following result.

| Mask | $AB$ | $CB$ | Joined with both sets of triangles | Passing the 42 cells |
|---|---:|---:|---:|---:|
| 7 | 14,512 | 26,714 | 14,513,092 | 0 |
| 25 | 11,871 | 43,332 | 17,019,776 | 0 |

All counts describe the indicated enumeration with its normalizations.
No enumeration of the 23 triangles based in $B$ is needed.

## Reproduction

From the repository root run

~~~sh
c++ -std=c++20 -O3 -march=native -fopenmp scripts/order_seven.cpp -o /tmp/check-seven
/tmp/check-seven --compare
OMP_NUM_THREADS=5 /tmp/check-seven
~~~

Both modes check a synthetic positive and negative instance of the last
test. The comparison mode uses one $AC$ packing per mask and also joins
directly in common coordinates for every shift. The counts agree at
36 and 162. The full check takes about 13 seconds on five threads here.
Omit the OpenMP option for a serial check.
