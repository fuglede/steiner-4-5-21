# The 18-point packing has at most 18 automorphisms

Let $U$ be any 18 surviving points, $G$ the group of the induced
packing, and $M$ its matching. The [order-16 exclusion](restriction18.md)
shows that $|G|$ divides 72. In fact

$$
 |G|\in\{1,2,3,4,6,8,9,18\}.
$$

At order 18 the action must be regular and the group abelian, either
$C_{18}$ or $C_6\times C_3$. The argument below concerns the restriction alone. It does
not assume that any symmetry extends to the three deleted points.

## How involutions constrain terminal triples

By the [fixed-point bound](restriction-groups.md#eighteen-surviving-points),
each nonidentity element fixes zero points or the two ends of a
matched pair. Elements of order three act freely.

Recall the [three-deletion criterion](three-deletions.md). Each pair
outside $M$ belongs to exactly three terminal triples, each of which
lies in a unique leave quadruple. The colours of these three leave
quadruples, given by their completing points, must all differ.
In particular no leave quadruple contains two terminal triples.
Each of the 144 terminal triples avoids $M$.

Suppose an involution has a transposition $e\notin M$. Among the three
terminal triples through $e$ it fixes at least one, so it has fixed
points $x,y$. The triple is $e\cup\{x\}$ or $e\cup\{y\}$. Its
unique leave quadruple must be fixed, hence is $e\cup\{x,y\}$.
Exactly one of the two indicated triples is terminal.

Consequently any fixed-point-free involution must be the simultaneous
swap $z$ of the nine pairs of $M$. If it occurs, $z$ is central and
$4\nmid |G|$. Indeed no cyclic group of order four with square $z$
can act freely on 18 points. If $s$ were a second involution, $s$
would fix a pair pointwise. It fixes an odd number of matched pairs
setwise, so swaps the ends of an even number of them. Thus $zs$ has
a multiple of four fixed points, necessarily zero. This would give
$zs=z$. The two possibilities for a subgroup of order four are both
excluded.

## A subgroup of order nine normalized by an involution

Suppose an abelian group $P$ of order nine acts on $U$. It acts freely
since each nonidentity element has a power of order three. It is also
regular on the nine pairs of $M$. Thus $U$ can be written as two
copies of $P$, matched at equal labels, with $P$ acting by translations.

We show that **no involution with fixed points can normalize $P$**.
Choose the origins to be the two fixed points. Conjugation induces
the same automorphism $\alpha$ of $P$ on both copies. Only zero is
fixed in $P$, so $\alpha(u)=-u$ for every $u$, since $u+\alpha(u)$
is fixed. The group generated together with $P$ consists of
translations and reflections $u\mapsto 2c-u$ about the nine centres $c$.

### Forced colours

A terminal triple cannot be stabilized by a nonidentity translation.
Otherwise its unique leave quadruple would be invariant as well,
impossible for a fixed-point-free element of order three. Nor can
it be fixed by two different reflections, whose product is a nonidentity
translation.

Each reflection swaps eight pairs outside $M$, four in each copy.
For each such pair it fixes exactly one terminal triple through the
pair by the involution argument. Hence $9\cdot8=72$ terminal triples
are fixed by a reflection. They form eight orbits of size nine.
All other 72 terminal triples are in four orbits of size 18.

For each of the 72 fixed triples we know its unique leave quadruple.
Some nonterminal triples lie in three of these forced quadruples.
Their colours must be different, by unique completion with each new
point. This gives extra tests beyond the three colours needed on
every pair outside $M$.

Run the [checker](../scripts/terminal_triples.py) from the project root.

~~~sh
python3 scripts/terminal_triples.py
~~~

For each of the eight transpositions at centre zero, try both choices
of fixed terminal triple and keep only orbits of size nine. Generate
all size-18 triple orbits avoiding $M$. Join choices of four of these
with the first eight orbits by counting degrees on the 12 pair orbits
outside $M$. The required total is three in every coordinate.

| $P$ | First eight orbits, choices | Free orbits available | Terminal families | Extra tests per family | Colourable |
|---|---:|---:|---:|---:|---:|
| $C_3\times C_3$ | 1 | 32 | 24 | 24 | 0 |
| $C_9$ | 64 | 30 | 144 | 6 | 0 |

For a given family use one variable per terminal triple and identify
the three colours with the nonzero elements of $\mathbb F_2^2$. The
three colours on a row must sum to zero. The rows are the 144 pair
tests and the extra tests above. Compute a binary kernel basis and
look for two vectors with full combined support using
[the earlier routine](three-deletions.md#verification-and-use). The
kernel dimension is six for the first group. For the second group the
dimensions $13,15,16,21$ occur $48,54,12,30$ times respectively.
The colouring test does **not** impose symmetry on any colours.

## Consequences for orders 18, 36 and 72

For order 18 the Sylow 3-subgroup is normal, so the involution must
be $z$. This gives the two abelian groups stated above. Both act
regularly since they contain the translations and swap the two copies.

Suppose $4\mid |G|$. No subgroup of order three is normal. Otherwise
its centralizer would have index at most two, and thus contain an
involution. This involution would have two fixed points, impossible
since a commuting element of order three acts freely on them.

For $|G|=36$ or 72 there are one or four Sylow 3-subgroups. At order
72 the normalizer of one of them has even order in either case, and
the same holds at order 36 with a normal Sylow subgroup. This
contradicts the reflection exclusion. At order 36 with four Sylow
subgroups, conjugation on the four gives a transitive subgroup of
$S_4$ of order dividing 36, hence of order four or twelve. Its kernel
has order nine or three. The first would be a normal Sylow subgroup,
and the second a normal subgroup of order three. Both are impossible.

## Orders 12 and 24

Again there must be four Sylow 3-subgroups. The conjugation action on
them is faithful. Indeed the kernel, contained in the normalizer of
one of them, has order dividing three or six respectively. A kernel
of order three or six has a unique subgroup of order three, normal in
$G$. A kernel of order two is central and its involution would commute
with an element of order three. Thus the group is $A_4$ or $S_4$
respectively, since the only index-two subgroup of $S_4$ is $A_4$.

Suppose $G=S_4$. Its nine involutions each fix two points. If $k$ of
its six elements of order four have fixed points, the number of point
orbits is

$$
 (18+9\cdot2+2k)/24.
$$

This forces $k=6$ and two orbits. Point stabilizers have order a
power of two, so the orbit sizes are six and twelve. Call them $X,Y$
respectively. The stabilizers on $X$ must be cyclic of order four,
since elements of order four fix points and stabilizers on $Y$ have
order two. Transpositions in $S_4$ must therefore fix their two points
on $Y$. The action on $Y$ is the usual action on ordered pairs of
distinct letters from four, since the stabilizer of such a pair is
generated by a transposition. Matching on $Y$ is reversal, as the two
ordered pairs fixed by each transposition are reverses.

On $X$ the action is conjugation on the six 4-cycles, whose
centralizers are the cyclic subgroups they generate. Matching there
pairs inverses. The eight triples in $X$ avoiding matched pairs are
all stabilized by elements of order three. Indeed each of the four
order-three subgroups gives two orbits of size three on $X$, each
avoiding matched pairs. No triple can be stabilized by two of these
subgroups, since they generate $A_4$, which is transitive on $X$
(the stabilizers in $A_4$ have order two). Thus none of the eight
triples is terminal.

Counting the $\binom62-3=12$ unmatched pairs in $X$ gives 36
terminal triples of type $2X+Y$. Counting the 72 crossing pairs
then gives 72 of type $X+2Y$. Exactly 36 terminal triples lie in $Y$.

A nonidentity element stabilizing a terminal triple in $Y$ cannot have
order three, by the unique leave quadruple. Its action on the triple
is faithful since three points cannot be fixed. Therefore the
stabilizer is trivial or generated by a single involution, necessarily
a transposition of $S_4$ since the fixed point is on $Y$.

Each of the six transpositions on the four letters fixes two points
of $Y$ and exchanges five pairs there. Of the five, one is matched
(the two reversed orders of the interchanged letters). Thus exactly
four terminal triples on $Y$ are fixed, by the involution argument.
This accounts for 24 of the 36 with no duplication. The remaining
12 would have trivial stabilizers in $S_4$, requiring orbits of size
24. This contradiction excludes order 24.

### The twelve-point orbit

If $G=A_4$, averaging the numbers of fixed points gives
$(18+3\cdot2)/12=2$ point orbits. Again these must have sizes six
and twelve, since the stabilizers are 2-groups. The action on $X$ of
size six is the same as the one just used, restricted to $A_4$.
Indeed the three subgroups of order two are conjugate. Each fixes
one matched pair on $X$ pointwise. The action on $Y$ is regular.
As above **exactly 36 terminal triples must lie in $Y$**.

There is no block inside $X$, since at most one could fit, and the
omitted point would then be fixed. The normal four-group acts on
the three matched pairs in $X$ by swapping the ends of any two.
The three quadruples consisting of two matched pairs are therefore
uncovered in $U$, since the four-group fixes no point. The remaining
twelve quadruples in $X$ form a single orbit. If they too were
uncovered, all fifteen quadruples would need three colours. Taking
their complementary edges in $X$ gives an edge colouring of $K_6$,
with incident edges requiring different colours. This is impossible
at a vertex of degree five. So exactly twelve blocks meet $X$ in
four points.

Write $n_i$ for the number of blocks of the restriction meeting $X$
in $i$ points. Counting points, pairs and triples in $X$ gives

$$
\sum_i i n_i=6\cdot140,\qquad
\sum_i\binom i2 n_i=15\cdot33-3,\qquad
\sum_i\binom i3 n_i=20\cdot6.
$$

Using $n_4=12$, $n_5=0$ and 504 blocks in all gives
$(n_0,\ldots,n_5)=(48,168,204,72,12,0)$.

For a triple $T$ in $Y$ let $b_T$ count the blocks through it inside
$Y$, $q_T$ the quadruples through it inside $Y$ left uncovered in $U$,
and $\delta_T$ its terminal indicator. Of the nine quadruples in $Y$
through $T$, the internal blocks cover $2b_T$, and the blocks with
one point in $X$ cover $6+\delta_T-b_T$. Hence

$$
b_T+q_T+\delta_T=3.
$$

A triple with nontrivial stabilizer has $\delta_T=0$, since its
stabilizer has order three and could not fix its unique leave quadruple.

The [twelve-point check](../scripts/twelve_points.py) takes under a
second on the development machine.

~~~sh
python3 scripts/twelve_points.py
~~~

Of the 66 five-set orbits on $Y$, 28 cover no quadruple twice. Choose
four orbits covering 240 distinct quadruples, giving 116 packings.
Of these, 96 have $b_T\le3$ for all triples. In each, use a binary
variable for each remaining quadruple orbit and one for each free
triple orbit. Solve the displayed equations on all 21 triple orbits
by branching on a variable in a row with fewest choices. This counts
all solutions of these necessary equations, even allowing colours
that might later prove inconsistent.

| Number of terminal triples in $Y$ | Solutions across all packings |
|---:|---:|
| 36 | 0 |
| 60 | 24 |
| 84 | 24 |

These are all the counts found. Neither attainable count agrees
with the required 36, excluding order 12.
