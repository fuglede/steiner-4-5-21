# A four-block bound on seven-sets

In any solution, let $t$ count seven-sets containing three blocks. Then

$$
 t\le 11341.
$$

By the [first two moments](moments.md) the numbers of seven-sets
containing exactly two blocks and no blocks are respectively

$$
 47880-3t\ge 13857,\qquad 20520-t\ge 9179.
$$

In particular some derived quadruple system has at most 540 triangles
in its [pair graph](pair-graph.md), since the sum of these 21 triangle
counts is $t$. All conclusions apply without any assumption of symmetry.
The [nine-set certificate](nine-sets.md) further reduces the bounds
on $t$ and the minimum triangle count to 9,526 and 453 respectively.

The proof below describes an exact certificate. Run
`python3 scripts/block_moments.py` from the project root to check it.
The [verifier](../scripts/block_moments.py) uses integers and rational
numbers throughout. It expands fourteen specific inequalities and finds
positive rational multipliers that cancel all auxiliary variables.

## Counting up to four blocks

Fix a design on the points $0,\ldots,20$. For a list of $r\le4$
five-sets let $N$ be the number of permutations $\pi$ of the points
sending **every** listed set to a block. This number depends only on
the cell sizes $v_k$ of the Venn diagram. Index a cell by the integer
whose $r$ binary digits indicate membership in the sets, so $v_0$
counts points outside the union. We use $i,j$ for single-bit masks.

The following recursion expresses $N(v)$ as a linear form in a constant
and counts of configurations. It is implemented in `embeddings`.

* With no sets the answer is $21!$. A repeated set may be deleted.
  Two sets meeting in exactly four points give zero.
* If $v_i>0$, choose a point $x$ belonging only to set $i$. Let
  $v^{-i}$ delete set $i$ by merging cells. For $k\ne0$ with bit $i$
  clear and $v_k>0$, form $v^{(k)}$ by moving $x$ to cell 0 and
  one point of cell $k$ to cell $k+i$. Then

$$
 (v_0+1)N(v)=N(v^{-i})-\sum_k v_k N(v^{(k)}).
$$

Indeed, for each permutation counted by $N(v^{-i})$ the images of the
other four points in set $i$ have a unique completion. Its preimage
is either $x$, a point of cell 0, or a point in one of the indicated
cells $k$. Each of the first $v_0+1$ choices gives the same count
$N(v)$ by symmetry of the labels. Each choice in cell $k$ gives
$N(v^{(k)})$. The recursion decreases either the number of sets or,
with that number fixed, their union size.

If no rule applies, use a variable counting **unordered** collections
of distinct blocks with that cell profile up to reordering the blocks.
For each such collection the number of permutations realizing it is

$$
 |\{\sigma\in S_r:\sigma v=v\}|\prod_k v_k!.
$$

The first factor counts admissible assignments of the listed sets
to the blocks. Then the bijections within cells are independent.

The certificate uses thirteen variables for four-block configurations
and one for three blocks. In `TYPES` each profile is the lexicographically
least tuple under permutations of the bits, with each cell size encoded
by one hexadecimal digit. The last profile, `e0020221`, has three
disjoint pairs and a common point inside the union. Its variable is
$t$, since a seven-set contains at most three blocks and their
complementary pairs must be disjoint. The script looks up every profile
it needs, so no classification of all profiles is required.

## Four elementary inequalities

The fourth and tenth variables in the one-based list `TYPES` are
nonnegative. For the next two inequalities fix two five-sets $A,B$
with intersection of size $h$ and sum over permutations sending both
to blocks. Call a five-set selected if its image is a block.

* For $h=1$ let $z$ count selected sets taking two points of
  $A\setminus B$ and three of $B\setminus A$ or vice versa.
  Sum $(z-3)(z-4)\ge0$, using that $z$ is an integer.
* For $h=2$ take selected sets using two points of each difference
  and one point of the intersection. Let $z$ be the count using
  the first common point minus the count using the second.
  Sum $z^2\ge0$.

Expanding gives linear forms in $N(v)$ with at most four sets,
including repeated sets on the diagonal. This is `anchored`.

## Ten squares from ordered pairs of sets

A word $w$ of length 21 on symbols $0,1,2,3$ encodes an ordered pair
of subsets by the two bits of each symbol. Put $f_\pi(w)=1$ if both
are five-sets sent to blocks by $\pi$, and zero otherwise.

For real vectors $u,u'$ indexed by words define a polynomial in
sixteen commuting variables by

$$
 P(u,u')=\sum_{w,w'}u(w)u'(w')\prod_{p=0}^{20}z_{w_p,w'_p}.
$$

In each monomial the exponent of $z_{ij}$ is exactly the cell size
$v_{i+4j}$ for the four sets. Define the linear functional $L$ on
monomials by returning $N(v)$, or zero if any set has wrong size.
Then $L(P(u,u'))$ is symmetric in $u,u'$ and

$$
 L(P(u,u))=\sum_\pi\left(\sum_w u(w) f_\pi(w)\right)^2\ge0.
$$

Here is how the ten choices of $u$ in `WITNESSES` can be specified and
evaluated without writing out the words.

### Starting vector

Take the row lengths in `shape` and arrange the 21 positions in these
left-aligned rows. In each column of height $h$, take the alternating
sum of all permutations of the symbols $0,\ldots,h-1$ down that
column. Multiply the signs across columns. This gives a vector $u_0$,
zero on all other words. Its polynomial $P(u_0,u_0)$ factors across
columns. The factor for height $h$ is

$$
 h!\det (z_{ij})_{0\le i,j<h}.
$$

In fact each relative permutation of the left and right symbols
occurs $h!$ times with its sign. The function `seed` multiplies
these determinants, dropping the common positive factor $\prod h!$.

### Symbol replacements

For $i<j$, replace $r$ occurrences of symbol $i$ by $j$ in all
possible ways and sum, extending the operation linearly to vectors.
On the left argument of $P$ this is the polynomial operator

$$
 \frac1{r!}\left(\sum_{k=0}^3 z_{jk}
 \frac{\partial}{\partial z_{ik}}\right)^r .
$$

Indeed each derivative marks one position, and each set of $r$
positions is marked in $r!$ orders. On the right argument use the
transposed rule. The function `change` divides by the step number
at every step and checks exact divisibility.

Each string in `WITNESSES` gives the six replacement counts in the
order $01,02,03,12,13,23$, applied **from right to left** to $u_0$.
Take the specified integer linear combination of the resulting
vectors as $u$. The function `square` uses bilinearity, counting
off-diagonal terms twice after applying $L$. All surviving monomials
in this calculation encode four five-sets.

## Combining the inequalities

Each row now has fifteen integer entries, with the constant term
first. Divide each row by the positive gcd of its entries. Using
only the fourteen nonconstant columns, solve for multipliers that
give zero on the four-block counts and $-1$ on $t$. The verifier
checks positivity of all fourteen multipliers and recomputes the
full combination. It gives

$$
 0\le
 \frac{106534823632925784736024659150675368263435532}
      {9393280131000138381801920053655505376591}
 -t <11342-t.
$$

This proves the bound by integrality. The certificate gives no
contradiction for smaller values of $t$.
