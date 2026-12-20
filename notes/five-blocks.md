# A limit of counting configurations of up to five blocks

Consider the following relaxation of the existence problem.

* Assign a nonnegative **integer** count to every isomorphism type
  of up to five distinct blocks meeting pairwise in at most three points.
  Count unordered families, with count one for the empty family.
* Require the equations obtained by fixing at most four blocks and
  completing any quadruple in all possible ways. Include all incidences
  of the quadruple with the fixed blocks.

**This relaxation has a solution.** In fact every allowed type can have
a strictly positive count. The associated local probabilities are
consistent through five queries, as explained below. The counts
do not establish the existence of an actual design.

## Certificate

Run [five_blocks.cpp](../scripts/five_blocks.cpp) from the project root.

```sh
c++ -std=c++20 -O3 scripts/five_blocks.cpp -o /tmp/check-five
/tmp/check-five
```

The certificate records only 481 counts. The rest are recovered by
unique completion, checking every equation including those that do
not determine a new count. The numbers were found by solving linear
constraints and adjusting a rounded solution to satisfy the equations
exactly. Verification uses just integer arithmetic.

| Blocks | Types | Prescribed counts | Sum of counts |
|---:|---:|---:|---:|
| 0 | 1 | 1 for the empty family | 1 |
| 1 | 1 | 0 | 1,197 |
| 2 | 4 | 0 | 715,806 |
| 3 | 31 | 1 | 285,129,390 |
| 4 | 609 | 13 | 85,111,122,915 |
| 5 | 33,272 | 467 | 20,307,513,927,519 |

The verifier checks 142,379 equations. The redundancy is deliberate
since we do not identify equivalent ways of placing the quadruple
under symmetries of the fixed family.

## Normalization and equations

As in the [four-block certificate](four-blocks.md), use Venn cell
sizes $v_k$ indexed by membership bitmasks, canonicalized by taking
the lexicographically least list under permutations of the blocks.
Let $x(v)$ be the proposed count. Put

$$
 y(v)=x(v)\cdot |\{\sigma:\sigma v=v\}|\cdot\prod_{k>0}v_k!,
 \qquad p(v)=\frac{v_0!\,y(v)}{21!}.
$$

Here $\sigma$ permutes the block indices. In a design $p(v)$ would
be the probability that a uniformly random relabelling sends all
the indicated sets to blocks. Set this probability to zero on a
conflict, and first drop duplicates when a list repeats a block.

For a family of $r-1$ distinct blocks, $1\le r\le5$, choose a
quadruple with $t_k$ points in cell $k$. We can skip quadruples
already covered by a listed block since the equations for these
hold automatically. Put $u=v_0-t_0$.

For each $k$ with $v_k>t_k$ try adjoining the quadruple and one
more point from cell $k$ as a new block. Write $w_k$ for the
resulting profile and omit a term if there is a conflict. The
completion equation in probabilities is

$$
 p(v)=\sum_k (v_k-t_k)p(w_k).
$$

For $k>0$ the unused cell of $w_k$ has size $u$. For $k=0$ it
has size $u-1$ and the coefficient is $u$. Multiplying by $21!/u!$
gives the exact equation checked in the code,

$$
 y(v)\frac{v_0!}{u!}=
 \mathbf1_{u>0}\,y(w_0)+\sum_{k>0}(v_k-t_k)y(w_k).
$$

The first term is omitted when $u=0$.

To generate all child profiles, the verifier goes through every
occupancy vector of a five-set meeting each parent block in at most
three points. Every nonempty valid family arises this way by deleting
a block. For each number of blocks we supply $x(w)$ only for profiles
with no point lying in exactly one block. For any other profile we
can remove a block with such a point and take its remaining four
points as the quadruple. The original profile then occurs as $w_0$.
Processing equations in decreasing order of $u$ ensures that all
the other terms are already known. The verifier checks every
recomputation for consistency, checks positivity and divisibility
to recover the $x(w)$, and checks their sums against $\binom{1197}r$.

## Local consistency

For any list of up to five quadruples, assign its possible joint
completions the probabilities $p$ of the corresponding block lists.
The extension equations show that summing over the last completion
gives the probability of the shorter list. Reordering gives all other
marginals as well. In particular these are probability distributions.
Thus positive integral configuration counts survive even with joint
completion probabilities for every five quadruples.

One can also ask whether specified five-sets are present or absent.
For a family $G$ of $g$ required blocks and a disjoint list $H$ of
forbidden blocks, $g+|H|\le5$, define

$$
 P(G,H)=\sum_{J\subseteq H}(-1)^{|J|}p(G\cup J).
$$

These numbers are nonnegative by the preceding observation, querying
one quadruple inside each candidate five-set. The verifier checks a
stronger ratio bound directly. Whenever $B$ is a new candidate,

$$
 (5-g)p(G\cup\{B\})\le p(G).
$$

Indeed this is checked in each equation using $r=g+1$. It also
gives nonnegativity by grouping terms of the inclusion-exclusion sum
in consecutive pairs of degrees. The sum of the unsigned terms at
degree $j+1$ is at most $(|H|-j)/((j+1)(5-g-j))$ times the sum
at degree $j$, by deleting each possible member of $J$.

The original quadruple coverage equations continue to hold after
multiplication by indicators of up to four prescribed presences
or absences and linear extension using $P$. This follows by expanding
the absence indicators and using the verified equations termwise.
Constraints involving more blocks, or additional inequalities such
as positivity of squares of sums, are outside this conclusion.
