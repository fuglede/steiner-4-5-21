# A compulsory imbalance on disjoint ten-sets

In **every** $S(4,5,21)$ there would be disjoint ten-sets $Y,Z$
with $b(Y)\le13$ and $b(Z)\ge17$, where $b$ counts internal blocks.
In particular, in the [partition criterion](split.md) we may require
$X$ to have at least 29 blocks and to contain a ten-set with at least 17.

## Three moments from complementation

Write $M_r(k)$ for the sum of $\binom{b(S)}r$ over all $k$-sets $S$.
A binomial coefficient with an out-of-range lower argument is zero.
We have

$$
 M_0(k)=\binom{21}k,\qquad M_1(k)=1197\binom{16}{21-k},\qquad
 M_2(k)=\frac{1197}2\sum_{i=0}^3 n_i\binom{11+i}{21-k}.
$$

Here $(n_0,n_1,n_2,n_3)=(256,540,320,80)$ counts other blocks
meeting a given block in exactly $i$ points. Indeed, writing
$\lambda=(1197,285,57,9,1)$ for the replication numbers, we have
$\sum_i\binom ij n_i=\binom5j(\lambda_j-1)$ by counting shared
$j$-sets. The formula for $M_2$ counts supersets of a union of two blocks.

For three distinct blocks the union size lies between 7 and 15.
Let $a_j$ count unordered triples with union size $j$ and put $t=a_7$.
Inside a 7-set, the pairs complementary to the internal blocks are
disjoint by uniqueness of quadruple coverage. Thus $b\le3$ there,
so $0\le3t\le M_2(7)=47880$.
The [four-block certificate](four-blocks.md) improves the upper bound
on $t$ to 11,341 and the [nine-set argument](nine-sets.md) to 9,526.
The weaker bound suffices here.

Set $p_k=\sum_{i=0}^4(-1)^i\binom ki\lambda_i$. Inclusion-exclusion
gives $b(S^c)=p_k-b(S)$. Expanding the third binomial coefficient gives

$$
 M_3(k)+M_3(21-k)=
 \binom{p_k}3 M_0(k)-\binom{p_k-1}2 M_1(k)+(p_k-2)M_2(k).
$$

For $k=0,\ldots,10$ these equations uniquely determine the third
moments once $t$ is specified. To see why, put

$$
 F(x)=\sum_{k=0}^{21} M_3(k)x^k
     =\sum_{j=7}^{15} a_j x^j(1+x)^{21-j}.
$$

The second equality counts supersets of each union. For any two
solutions of the complement equations of this form, the difference
$D$ satisfies $D(x)=-x^{21}D(1/x)$ and is divisible by $x^7(1+x)^6$.
It has degree at most 14 by the reciprocal identity, and vanishes at 1.
Hence it is a scalar multiple of $x^7(1-x)(1+x)^6$, whose coefficient
at degree 7 is one.

A particular arithmetic solution at $t=0$ has coefficients $a_7$ through
$a_{15}$ given by

```text
0, 526680, 6910680, 34042680, 78491280,
93509640, 55289430, 14986440, 1372560
```

This vector can be checked by substitution in the eleven displayed
equations. It need not come from a design. Adding $t x^7(1-x)(1+x)^6$
to its polynomial now gives the general solution. In particular

$$
 (M_0,M_1,M_2,M_3)(10)=(352716,5228496,36398376,158051880+5t).
$$

## Integer bounds

Summing the following polynomials over all ten-sets with $u=b(S)$ gives

$$
 \sum (u-14)(u-16)(u-17)=-683088+30t<0,
$$

$$
 \sum (u-13)(u-14)(u-16)=31920+30t>0.
$$

The signs use $0\le t\le15960$. In each product the factors with
consecutive roots have nonnegative product at every integer. The first
identity therefore forces some ten-set with at most 13 blocks, the second
a ten-set $Z$ with at least 17. To make the two sets disjoint, note
that the complement of $Z$ has at most $42-17=25$ blocks. Its eleven
ten-subsets have at most $6\cdot25/11<14$ blocks on average, so one
of them serves as $Y$.

Run `python3 scripts/moments.py` from the repository root to verify
the arithmetic. The script checks the two endpoints of the affine
identities by integer operations.
