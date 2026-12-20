# No fixed-sum packing on sixteen residues

**Theorem.** No $S(4,5,21)$ contains all five-sets of a prescribed
sum on any 16 distinct residues modulo 17. This applies to every
labelling and does not assume any symmetry.

The [earlier overlap and involution argument](residue-symmetry.md)
showed that any such extension would be asymmetric. We can rule it
out by testing just **one** of the five points outside the packing,
with a different choice of point in the two cases.

## How many blocks are prescribed?

Translate the labels to put the target sum at zero, using invertibility
of 5. Write $a$ for the omitted label, $U$ for the 16 labelled points and
$A$ for the other five points of the proposed system. On all 17 labels
there are 364 zero-sum five-sets,
with 108 through zero by direct counting and 107 through each other
point by scaling. Thus we prescribe 256 blocks if $a=0$ and 257
otherwise. By inclusion-exclusion $b(U)=257-b(A)$.

In the 256-block case no further block $S$ can lie in $U$. If its
sum is $s\ne0$, for each $x\in S$ the zero-sum completion $x-s$ of
$S\setminus\{x\}$ must lie in $S$ or be zero. Otherwise the quadruple
is repeated. Repeated subtraction of $s$ cycles through the field,
so $S$ must be the initial segment $s,2s,3s,4s,5s$ of the nonzero
multiples. Their sum $15s$ differs from $s$. Thus the packing is
exact in both cases, and $A$ is a block exactly when $a=0$.

Scaling by $a^{-1}$ in the second case reduces it to $a=1$.

## Which point must extend the packing?

For $x\in A$, put $W=U\cup\{x\}$ and let $z$ be the unique completion
of $A\setminus\{x\}$. Thus $z\in W$. Write $d(S)$ for the degree
of $S$ in $U$ and $d'(S)$ for its degree in $W$.

* If $a=0$, then $A$ is a block, so $z=x$ for every $x$. The
  quadruple $\{1,2,3,8\}$ has no completion in $U$, since its
  zero-sum completion would repeat the point 3. Choose $x$ to be
  the completion of this quadruple.
* If $a=1$, choose $x$ so that $z$ has label 5. This is possible
  because $d(\{5\})=81$ by counting in the prescribed packing.
  Indeed for any $u\in U$, inclusion-exclusion gives

$$
 d(\{u\})=285-5\cdot57+10\cdot9-10+
 \#\{x\in A:(A\setminus\{x\})\cup\{u\}\text{ is a block}\}.
$$

The constant part is 80. Hence exactly one choice of $x$ works
for $u=5$. The checker verifies the value 81 directly.

## Degree tests for any one-point extension

These constraints apply to an arbitrary induced packing on 16
points. Excluding the four points outside $W$ gives

$$
 d'(\{u\})=107+\mathbf1_{u=z},\qquad
 26\le d'(E)\le27,\qquad d'(T)\ge5
$$

for points, pairs and triples in $W$. For a point the constant
part is $285-4\cdot57+6\cdot9-4$. For a pair it is
$57-4\cdot9+6=27$, from which we subtract the number of triples
of deleted points that complete the pair to a block. At most one
such triple is possible since any two intersect in two points.
For a triple, at most four of its nine blocks are lost.

In fact every pair containing $z$ has degree 27. The pairs of
degree 26 are exactly the edges of four disjoint perfect matchings
on $W\setminus\{z\}$. Each triple of deleted points pairs the fourth
deleted point with $z$, and pairs the remaining 16 points with each
other.

Let $\mathcal Q$ be the leave of $U$, consisting of the quadruples
in no prescribed block. Introduce a bit $X_Q$ for each member,
indicating whether $Q\cup\{x\}$ is a block. For $S\subseteq U$ put

$$
 n(S)=\sum_{Q\supseteq S} X_Q=d'(S)-d(S).
$$

For a point $u\in U$ require $n(\{u\})=107+\mathbf1_{u=z}-d(\{u\})$.
For a pair $E\subset U$ require

$$
 \max(5,26-d(E))\le n(E)\le27-d(E)
$$

with equality on the right if $z\in E$. The additional lower
bound 5 follows by applying the triple bound to $E\cup\{x\}$.

For triples $T\subset U$, require $n(T)\le1$ by uniqueness of the
completion of $T\cup\{x\}$. If $d(T)=4$, then $n(T)=1$ is forced by
the triple bound. Define $Y_T=1-n(T)$, using the constant zero
instead of a variable when $d(T)=4$. Double counting gives

$$
 \sum_{T\supseteq E}Y_T=14-2n(E),\qquad
 \sum_{T\ni u}Y_T=105-3n(\{u\}).
$$

The checker imposes the corresponding intervals on these two sums.
They help detect inconsistent partial choices early.

## Verification

Run [the checker](../scripts/residue_extension.cpp) from the project root.

```sh
c++ -std=c++20 -O3 scripts/residue_extension.cpp -o /tmp/check-extension
/tmp/check-extension
```

All constraints have the form of lower and upper bounds on sums of
bits. Whenever the upper bound is attained, set all remaining bits
of that row to zero. If all remaining bits are needed to meet the
lower bound, set them to one. Reject any row whose bounds cannot be
met. After propagation, choose an unfinished triple row
$n(T)+Y_T=1$ and try every possible position for its one. Every
variable occurs in a triple row. The code checks all bounds at a leaf.

As positive controls, for both omitted labels it first restores the
zero-sum packing on 17 labels with $z$ the point labelled zero,
without prescribing an extra block. Both controls pass these necessary
conditions. With the choices of $x,z$ forced above, the results are

| Omitted label | $X$ variables | $Y$ variables | Nodes visited | Extensions |
|---|---:|---:|---:|---:|
| 0 | 540 | 304 | 377,508 | 0 |
| 1 | 535 | 296 | 447,819 | 0 |

Thus in each case even one necessary 17-point packing fails to exist.
