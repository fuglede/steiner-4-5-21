# Signed transversal covers

Use the [cyclic actions and notation](antipodal.md) of order two or
four. We can decide whether the remaining transversal equations admit
**integer** coefficients, allowing negative values. In addition to
the binary test there is just one extra congruence, modulo four, when
the other blocks correctly cover the nontransversal quadruples.

The extra condition rules out ten of the eighteen candidate stars
in a family with a regular cyclic group on the 20 points. This test
does **not** require the full group of the star to extend.

## The two tests

Assume we have chosen all blocks except transversal five-sets,
covering every nontransversal quadruple once and every transversal
quadruple at most once. The choices must respect the specified
action. Write $L$ for the remaining quadruple orbits.

* For order two, use the [alternating-bit test](antipodal.md#the-order-two-test).
  Also, on choosing one point of each of the ten pairs, the
  number of quadruples of the central star inside the resulting ten-set
  must be even.
* For order four, use the [carry test](antipodal.md#the-order-four-test).
  Also, sum the four positions modulo four on each of the 60 free
  orbits of the central star, taking one representative per orbit.
  **The total must be zero modulo four.** Simultaneous rotation changes
  the sum by zero modulo four.

In either case, these two tests together are necessary and sufficient
for a signed cover of $L$ by transversal five-set orbits. All orbits
are available. An orbit hitting an already covered quadruple would
need cancellation there. Only a **nonnegative** integral cover would
give a design.

For an actual design the order-two condition on a ten-set $X$ has
a direct proof. Its ten opposite points $sX$ contain the same
number of blocks. The [11 + 10 identity](split.md) applied to
$X\cup\{p\}$ and $sX$ gives $2b(X)+|A[X]|=42$, with $A[X]$ the
star quadruples inside $X$.

## The new row modulo four

Use the same orbits as in the binary test. For a quadruple $Q$ let

* $v(Q)=\min(j,4-j)$ at order two, with $j$ its number of one bits,
* $v(Q)$ be the sum of its four positions modulo four at order four.

Each row is invariant and sums to zero modulo four over the five
faces of any transversal five-set. For order two the totals for
zero, one or two one bits are 0, 4 and 8, with the other cases
obtained by inversion. For order four each position occurs four
times. Over all quadruple orbits the total is divisible by four,
checked by enumeration. We show that $vL=0\pmod4$ is the stated
extra condition.

For order two, of the 24 triple orbits in each $T_i$, exactly 18
use both bits. Indeed the 36 two-set orbits with different bits
each occur once and each mixed triple uses two. Inserting the two
possible bits at $i$ contributes 1 for a constant triple and 3 for
a mixed triple. Thus each $D_i$ contributes $6+3\cdot18=60$.
In $A$ let $n_j$ count quadruple orbits with $v=j$. We have
$n_0+n_1+n_2=120$ and $4n_0+n_1=120$ by counting constant triple
orbits. Thus $vA=n_1+2n_2=120+2n_0$. Choosing the zero bits as
the ten-set gives exactly $n_0$ star quadruples. Any choice of
representatives can be called the zero bits.

For order four, in each cycle take the opposite pair at positions
0 and 2. For each of its 24 triple orbits under the half-turn,
with positions summing to $z$, adjoining 0 and 2 gives the weights
$z$ and $z+2$. Each other opposite pair occurs in eight of the
triple orbits, by counting the two-set orbits through that pair.
Both points of a pair have the same position parity. Thus the sum
of $z$ over the 24 triples is even. Each cycle contributes zero
modulo four. Only $vA$ remains.

## The integer image

Use the integer matrix $M_{i,k}$ with one column per transversal
$k$-set orbit. Its entries count the $i$-subsets of a representative
according to their orbits. Write $B=M_{4,5}$, let $m$ be its number
of rows, and write $w$ for the binary test row represented by zeros
and ones. For **any** integer vector $y$ of length $m$, the system
$Bx=y$ has an integer solution exactly when

$$
\begin{aligned}
 M_{i,4}y&=0\pmod{5-i} &&(0\le i\le3),\\
 wy&=0\pmod2, & vy&=0\pmod4.
\end{aligned}
$$

The first four conditions follow from $M_{i,4}B=(5-i)M_{i,5}$.
They hold automatically for $L$. For $1\le i\le3$ they count
uncovered quadruples through an actual transversal $i$-set, since
its stabilizer is trivial. Of the original $\binom{21-i}{4-i}$,
each chosen block through the set removes $5-i$. For $i=0$ divide
the total remaining quadruple count by the group order, coprime to five.

**Bounding the modulus.** Every transversal quadruple $Q$ lies in
a transversal nine-set. In that nine-set weight each five-set meeting
$Q$ in $j$ points by the corresponding entry of $(12,-3,2,-3,12)$,
indexed from zero. At a quadruple meeting $Q$ in $k$ points the
sum is $(k+1)a_k+(4-k)a_{k+1}$, dropping the second term for $k=4$.
This is 60 at $Q$ and zero elsewhere. Projecting to orbits proves
$60\mathbb Z^m\subseteq B\mathbb Z^n$ for $n$ columns. It now suffices
to solve modulo 3, 4 and 5, use the Chinese remainder theorem on the
coefficients and correct a multiple of 60.

**Modulo five.** On a transversal nine-set the four-face incidence
matrix has rank 125 modulo five. The checker verifies this on the 126
quadruples. Thus a row annihilating $B$ gives a constant weight on
the quadruples of each such nine-set. This forces a global constant.
We may change one point of a transversal quadruple at a time, with
each union transversal, using a spare pair as an intermediate step
when changing to the opposite point. Each step fits in nine points.
So the only test is the total modulo five.

**Modulo three.** The ranks of $M_{2,4}$ and $B$ are 80 and 1,600
at order two, and 40 and 800 at order four. The sum in each case
is $m$, proving sufficiency by the matrix identity.

**Modulo four.** In the following argument all ranks are binary.
Form the stacked matrix
$$
     K=\begin{bmatrix}B\\ M_{3,5}\\ wB/2\end{bmatrix}
$$
where the last row is divided over the integers before reduction.
Let $E$ be $M_{1,4}$ with $v$ appended as an extra row. The ranks are

| Group order | $m$ | $B$ | $K$ | $E$ |
|---:|---:|---:|---:|---:|
| 2 | 1,680 | 1,280 | 1,670 | 10 |
| 4 | 840 | 640 | 835 | 5 |

First solve $Bx=y\pmod 2$ by the [binary criterion](antipodal.md).
For the remaining error $z=(y-Bx)/2\pmod2$ we have $Ez=0$. The
corrections available at this stage form the subspace

$$
 H=\{Bu/2\pmod2:u\text{ integral},\ Bu=0\pmod2\}.
$$

It lies in $\ker E$ since $EB=0\pmod4$ and contains the binary image
of $B$ by taking even $u$. Modulo this image each member of $H$ is
distinguished exactly by its $M_{3,4}$ and $w$ values, by the binary
criterion. On $Bu/2$ these values are $M_{3,5}u$ and $(wB/2)u$.
The image of the last two parts of $K$ on the kernel of its first
part has dimension $\operatorname{rank} K-\operatorname{rank} B$.
Consequently $\dim H=\operatorname{rank} K=m-\operatorname{rank} E$.
Thus every $z\in\ker E$ can be corrected, proving sufficiency.

## Example family and verification

Run [signed_transversals.py](../scripts/signed_transversals.py) with
`python3 scripts/signed_transversals.py`. The rank calculations use
exact finite-field arithmetic.

Suppose the central star admits both simultaneous rotation of all
five cycles and a cyclic shift of their labels, with all 45 unions
of opposite pairs present. These commuting actions generate a regular
cyclic group of order 20. The checker groups the 840 transversal
quadruple orbits under the label shift. Each group has five members.
It discards groups repeating a triple orbit and covers all 240
triple orbits exactly once by branching on an uncovered orbit.

There are **18 labelled stars** for this specified action. All pass
the binary carry test. Ten have $vA=2\pmod4$ and eight have
$vA=0\pmod4$. The same ten fail the ten-set parity test for the
half-turn alone. Thus those ten cannot even extend with that
involution. No extension of any of the other eight is known.
