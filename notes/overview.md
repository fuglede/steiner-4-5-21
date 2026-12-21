# How the results fit together

The [Lean challenge](../lean/Challenge.lean) asks for **either** one
system **or** a proof that none exists. Both targets remain open.

[![The order bound and two exclusions leave nine possible groups. One example settles existence. All nine cases must fail for nonexistence.](figures/cases.svg)](figures/cases.svg)

**Blue** marks established facts or tests. **Green** marks an excluded
case. **Amber** marks a restricted case that remains open. **Rose**
marks an unresolved goal or the unrestricted asymmetric case. The
colours describe mathematical results. The partial proofs are in the
notes and checkers, outside Lean.

Only the split by **full** automorphism group above is exhaustive and
disjoint. An example in any case would settle existence. Even excluding
every nontrivial symmetry would still leave the first case.

In the dependency graphs below, a solid arrow runs from an input to a
result using it. Dotted arrows show a stronger bound or a relationship
between methods. Follow the links beneath each graph for the proofs.

## Three exact routes to a construction

```mermaid
flowchart TD
    part["Split into 11 and 10"] --> match["Colour both leaves<br/>and match at each triple"]
    moments["Ten-set moments"] --> prune["At most 13 blocks<br/>on the ten-point side"]
    part --> prune
    prune --> match
    pack["504 blocks on 18 points"] --> kernel["Check degrees and find<br/>two kernel vectors with<br/>full combined support"]
    small["364 blocks on 17 points"] --> colour["Colour the leave with<br/>two binary coordinates"]
    pasch["Pasch bound"] --> limit["May assume at most<br/>eight collisions"]
    limit --> solve["Solve for matchings<br/>on the four colours"]
    colour --> solve
    match --> route["Any one exact test"]
    kernel --> route
    solve --> route
    route -->|one success| yes["YES · exhibit a system"]
    route -->|all candidates fail| no["NO · rule out all systems"]
    classDef fact fill:#e6f0ff,stroke:#5483bf,color:#152942
    classDef goal fill:#fce8ee,stroke:#bc6e8e,color:#742c4b
    class part,match,moments,prune,pack,kernel,small,colour,pasch,limit,solve,route fact
    class yes,no goal
```

Each test is necessary and sufficient on its own. For the
[11 + 10 split](split.md), the [moment bound](moments.md) lets us
choose a favourable partition. For the [18-point test](three-deletions.md),
the two vectors specify all missing blocks. The *leave* consists of
the quadruples left uncovered by the packing. The
[17-point test](four-extension.md) extends the [rank test](four-deletions.md)
and uses a bound on Pasch configurations to reduce the last step
to linear equations in at least 105 deletions. No route currently
has a successful candidate or a proof that all candidates fail.

## Why the symmetry cases look this way

```mermaid
flowchart TD
    split["11 + 10 identity"] --> fixed["Fixed point bound"]
    fixed --> two["Involutions fix 1 or 3 points"]
    fixed --> three["Order 3 fixes no point"]
    fixed --> five["Order 5 fixes one point"]
    two --> four["Order 4 · cyclic or Klein"]
    four --> antipodal["Cyclic star parity test"]
    antipodal --> signed["Signed covers<br/>extra test modulo four"]
    four --> klein["Unique Klein four star"]
    two --> six["Order 6 · cyclic or symmetric"]
    three --> six
    two --> ten["Actions of order 10"]
    five --> ten
    ten --> cyclic["Cyclic 10 excluded"]
    ten --> dihedral["Dihedral 10 excluded"]
    cyclic --> bound["At most 7 automorphisms"]
    dihedral --> bound
    published["Published order list"] --> bound
    seven["Order 7 acts on three cycles"] --> tags["One tag distribution excluded<br/>25 remain open"]
    classDef fact fill:#e6f0ff,stroke:#5483bf,color:#152942
    classDef closed fill:#ddf5eb,stroke:#489274,color:#095039
    classDef partial fill:#fff3d4,stroke:#bf8b2e,color:#743909
    class split,fixed,two,three,five,ten,published,bound,seven,antipodal,signed,klein fact
    class cyclic,dihedral closed
    class four,six,tags partial
```

* The [partition identity](split.md) bounds an eleven-set by 42 blocks.
  This feeds the [fixed point argument](dihedral.md#fixed-points) for
  orders two and five and the [order-three argument](order-six.md#common-restrictions).
* If a permutation has order four, the points moved by its square form
  whole four-cycles. Only one of the possible fixed point counts for
  the square leaves a multiple of four moved points. Hence the generator
  fixes one point and has five four-cycles. The [parity test](antipodal.md)
  excludes some stars for this action and gives a related equation
  for involutions with one fixed point. The [integer version](signed-transversals.md)
  adds a congruence modulo four. The [Klein four](klein.md)
  calculation determines the entire star at its fixed point.
* The [two order-six reductions](order-six.md) and the
  [order-seven calculation](order-seven.md) leave different kinds of
  choices. Their counts measure intermediate configurations, not numbers
  of solutions. A tag records an orbit of blocks with four points in
  one cycle and one point in another.
* The [cyclic](cyclic.md) and [dihedral](dihedral.md) exclusions together
  remove order ten from the [published list](https://doi.org/10.1002/jcd.21370).
  The full group can therefore have order 1 through 7. Orders four
  and six each contribute two group types.

## Counting without assuming symmetry

```mermaid
flowchart TD
    pairs["Pair counts and moments"] --> seven["Seven-set colouring<br/>at least 1,602"]
    pairs --> four["Four-block inequalities<br/>at least 13,857"]
    pairs --> nine["Overlapping nine-sets<br/>at least 19,302"]
    pairsGraph["Pair graphs of stars"] --> seven
    seven -. stronger bound .-> four
    four -. stronger bound .-> nine
    four --> disjoint["Four disjoint blocks or<br/>many ten-set splittings"]
    disjoint --> common["Without four disjoint blocks<br/>at least seven large overlaps"]
    pairsGraph --> common
    four -. same counting method .-> five["Five-block equations still<br/>have a positive integer solution"]
    nine --> triangles["Some star has at most<br/>453 triangles"]
    pairsGraph --> triangles
    classDef fact fill:#e6f0ff,stroke:#5483bf,color:#152942
    class pairs,seven,four,nine,pairsGraph,disjoint,common,five,triangles fact
```

The three lower bounds count **seven-sets containing exactly two
blocks**. The [elementary bound](seven-sets.md), [four-block bound](four-blocks.md)
and [nine-set bound](nine-sets.md) use the [pair counts](moments.md).
The [pair graph](pair-graph.md) translates a different seven-set
count into triangles. The [matching inequality](matchings.md) uses
the four-block calculation. The [overlap bound](pair-overlap.md)
relates these splittings and four-cycles in the pair graphs to the
triples shared by two derived triple systems.
The [five-block certificate](five-blocks.md)
shows why the local counting equations alone cannot yield a contradiction.

## Stars and deleted points

A **star** is the quadruple system obtained by removing a point from
all blocks containing it. Any solution has 21 stars.

```mermaid
flowchart TD
    split["11 + 10 identity"] --> rank["At most one split star"]
    stars["21 stars"] --> signs["Their signs multiply to 1"]
    stars --> overlap
    rank --> overlap["At least 20 stars retain<br/>rank 17 after at least<br/>186 of 190 pair deletions"]
    two["Two-deletion colouring"] -. same method .-> overlap
    overlap --> rigid["Three exceptional types<br/>force asymmetry"]
    fixed["Fixed point restrictions"] --> rigid
    two --> small19["Group order divides 8<br/>on 19 points"]
    small["Group order divides 72<br/>on 18 points"] --> small19
    three["Three-deletion criterion"] --> small
    small --> bound["At most 18 automorphisms<br/>on 18 points"]
    reflections["Terminal triple colours<br/>under reflections"] --> bound
    bound --> lower["At most 9 or regular<br/>abelian of order 18"]
    twelve["Twelve-point orbit check"] --> lower
    halves["Matched pair, parity and<br/>regular group enumeration"] --> small
    test17["Four-deletion colouring"] --> small17["Group order divides 16<br/>on 17 points"]
    groups["Order-32 subgroup check"] --> small17
    aut["Group order at most 7"] --> projective["Projective star still open<br/>only group orders 1 or 5"]
    fixed --> projective
    classDef fact fill:#e6f0ff,stroke:#5483bf,color:#152942
    classDef partial fill:#fff3d4,stroke:#bf8b2e,color:#743909
    class split,rank,stars,signs,overlap,two,rigid,fixed,small,small19,bound,reflections,three,halves,aut,test17,small17,groups,lower,twelve fact
    class projective partial
```

The [rank argument](star-ranks.md) feeds the [overlap classification](star-overlap.md).
Independently, the [star signs](star-signs.md) must multiply to one.
The group bounds after [two](restriction-groups.md), [three](restriction18.md)
and [four deletions](restriction17.md)
include symmetries of a packing that need not extend to the full design.
[Terminal triple colours](terminal-triples.md) help exclude the three
largest orders left by the divisibility bound on 18 points.
A [twelve-point orbit check](terminal-triples.md#the-twelve-point-orbit)
also rules out order 12.
The [projective star](projective-star.md) is a conditional case.
An asymmetric design could still contain one.

## Labelled constructions

```mermaid
flowchart TD
    four["Rank test on 17 points"] --> equal["On 17 points equal sums<br/>force constant labels"]
    four --> weak["An extension of 16 residues<br/>would be asymmetric"]
    fixed["Fixed point restrictions"] --> weak
    weak -. stronger result .-> residues["Full fixed-sum packing on<br/>16 residues mod 17 excluded"]
    test["One-point extension test"] --> residues
    equal -. same method .-> small["Equal sums on 16 points<br/>cyclic differences of order at most 4"]
    residues --> small
    classDef fact fill:#e6f0ff,stroke:#5483bf,color:#152942
    classDef closed fill:#ddf5eb,stroke:#489274,color:#095039
    class four,equal,weak,fixed,test,small fact
    class residues closed
```

The [17-point rank test](four-deletions.md) handles distinct residues
modulo 17. The [sumset argument](constant-sums.md) extends the result
to arbitrary abelian labels. The [earlier asymmetry condition](residue-symmetry.md)
has been superseded by the [one-point extension obstruction](residues.md).
The [16-point theorem](sixteen-sums.md) uses that obstruction and the
sumset method from the 17-point proof.

## Other construction tests

```mermaid
flowchart TD
    split["11 + 10 identity"] --> paired["Ten pairs with both<br/>minimum supports excluded"]
    plane["Projective plane lines"] --> direction["Single direction for<br/>every matching excluded"]
    dual["Weights on quadruples"] --> mod["Modulo 21<br/>at least eight sums"]
    dual --> del["From 23 points<br/>replace at least 315 blocks"]
    deg["16-point degrees and<br/>overlapping stars"] --> trans["At most nine complete<br/>binary translation orbits"]
    classDef fact fill:#e6f0ff,stroke:#5483bf,color:#152942
    classDef closed fill:#ddf5eb,stroke:#489274,color:#095039
    classDef partial fill:#fff3d4,stroke:#bf8b2e,color:#743909
    class split,dual,deg,mod,del,trans fact
    class paired,direction closed
    class plane partial
```

These tests can overlap one another and any of the group cases. Each
row gives the precise restriction.

| Starting point | What has been ruled out |
|---|---|
| [Ten pairs and a centre](paired.md) | Simultaneous minimal support in both families, assuming all 45 paired blocks. The proof uses the [11 + 10 identity](split.md). |
| [Lines of the projective plane](plane.md) | Using a single direction for each matching on a collinear triple. |
| [Delete two points from a derived 23-point system](delete-two.md) | Keeping more than 756 blocks from any of the specified projective constructions. |
| [Binary translations on 16 points](translations.md) | Keeping ten or more complete translation orbits. |
| [Sums modulo 21](modular-sums.md) | Using fewer than eight sums, or using the same sum for more than 597 blocks. |

There is no argument that a design must come from any one of these
starting points. The [project guide](../README.md) lists the reproduction
commands.
