# The maximum size of a Sidon set in eleven binary dimensions

**Computer-assisted result.** The maximum is **48**. Both exhaustive completion implementations excluded 49 in all 1,674 eligible affine classes. Direct enumeration verified the matching 48-point construction. Consequently the optimum minimum distance of a binary linear code of length 48 and dimension 37 is **4**.

A binary Sidon set has distinct XORs for every unordered pair of distinct points. Equivalently, four distinct points never sum to zero. A 48-point set is known. To determine whether 48 is the maximum, it suffices to decide whether a 49-point set exists. Every larger set contains a 49-point subset.

Czerwinski and Pott reported lower and upper bounds of 48 and 58 and identified eleven as the first dimension with unknown maximum. The corresponding Code Tables entry lists the optimum minimum distance of a binary linear code of length 48 and dimension 37 as either four or five. [Published Table 2](https://doi.org/10.1016/j.jcta.2025.106129) · [Code Tables entry](https://www.codetables.de/BKLC/BKLC.php?q=2&n=48&k=37)

## 1. Every 49-point candidate has a large nine-dimensional section

For a Sidon set $P$ of size $n$ in a binary space of order $N$, put $s_u=\sum_{x\in P}(-1)^{u\cdot x}$. Write $M_j$ for the sum of $s_u^j$ over nonzero character indices. Character orthogonality gives
$$
M_2=Nn-n^2,\qquad M_4=N(3n^2-2n)-n^4.
$$
Indeed, an ordered zero-sum quadruple consists of two equal pairs; the three pairings count each all-equal quadruple three times. A character with absolute value $b$ splits the set into parallel hyperplanes, the larger holding $(n+b)/2$ points.

For $n=49$, $N=2048$, the ratio $M_4/M_2$ exceeds 81. It is a weighted mean of squared character values. The values are odd, so some ten-dimensional affine hyperplane contains at least 30 points. Select any 30 and take affine coordinates on that hyperplane. For $n=30$, $N=1024$, the same identities give $64M_2-M_4=15120$.

If every nine-dimensional half of this 30-point set held at most 19 points, every nontrivial character value would have absolute value at most eight. Let $z$ be the XOR of the 30 points. At least 511 nonzero character indices are orthogonal to $z$. For each of them the count of negative summands is even, so $s_u\equiv2\pmod4$. Each contributes at least 240 to $s_u^2(64-s_u^2)$, and all other contributions would be nonnegative. This contradicts $15120<511\cdot240$. Hence a largest affine nine-dimensional section of the original set has size $M\ge20$.

## 2. Generate every possible nine-dimensional section

In dimension $d$, any affinely spanning set contains an affine basis. Send this basis to $0,e_1,\ldots,e_d$. Given a current set $P$, the possible additional points are exactly the points outside $P$ and its distinct triple sums. Adjoin each such point and keep one representative per affine equivalence class. This induction covers every affinely spanning Sidon set, because its points outside a chosen basis may be added in any order.

For a list of $k$ points, the values of all affine binary functions on the list form a binary code of dimension $d+1$. Two spanning point lists are affinely equivalent exactly when a coordinate permutation identifies these codes. In fact, the augmented point matrices have the same row space after permutation, and the change of row basis preserves the constant-one affine function. It therefore induces an affine change of point coordinates.

To identify equal classes, form a colored incidence graph of the $k$ points and the supports of codewords. Take all nonzero words through the first Hamming weight that spans the code. This choice is invariant under coordinate permutations, and the selected words recover the full code. A color-preserving isomorphism of these graphs is therefore sufficient and necessary. The program uses nauty for canonical labeling. A second construction using the orthogonal code of affine dependencies gave **byte-identical point representatives at every size** in both dimensions. [Catalogue generator](verification/sidon_direct_catalogue.py)

In dimension eight the affinely spanning catalogue ends with one size-18 class and no size-19 class. A size-19 set could not have affine dimension at most seven because its 171 distinct nonzero pair XORs would have only 127 available values. Consequently every nine-dimensional section of size at least 20 must span its nine-space. The dimension-nine catalogue runs through size 25, where it becomes empty.

| Size | Full-span affine types in dimension 8 | Full-span affine types in dimension 9 |
|---:|---:|---:|
| 10 | 3 | 1 (basis) |
| 11 | 4 | 3 |
| 12 | 5 | 7 |
| 13 | 5 | 11 |
| 14 | 5 | 23 |
| 15 | 5 | 51 |
| 16 | 3 | 125 |
| 17 | 1 | 332 |
| 18 | 1 | 908 |
| 19 | 0 | 1,695 |
| 20 | 0 | 1,681 |
| 21 | 0 | 738 |
| 22 | 0 | 127 |
| 23 | 0 | 8 |
| 24 | 0 | 1 |
| 25 | 0 | 0 |

For each section $A$ of size $M$, find its largest affine eight-dimensional half of size $b$ by inspecting all 511 nonzero characters. If $A$ is a largest nine-dimensional section of a 49-point set, each of the seven other cosets of this eight-space's direction holds at most $M-b$ points. Its union with the selected eight-space lies in a nine-space. Thus $49\le b+7(M-b)$. This leaves the following finite search.

| Largest nine-section $M$ | Catalogue types | Types passing the inequality |
|---:|---:|---:|
| 20 | 1,681 | 846 |
| 21 | 738 | 695 |
| 22 | 127 | 124 |
| 23 | 8 | 8 |
| 24 | 1 | 1 |
| **Total** | **2,555** | **1,674** |

## 3. Exhaust all completions of each section

Translate the nine-space of $A$ to zero in the two-dimensional quotient. Write the occupied point sets in the other three cosets as $B,C,D$ in order of nonincreasing size $k,l,m$. Their sizes sum to $49-M$. A linear change in the quotient puts $B$ and $C$ on a basis. A shear translates their shapes independently, while $D$ remains free. All coordinates within a layer are nine-bit integers.

Every layer must be Sidon, their internal difference sets must be pairwise disjoint, and $D$ must avoid $A+B+C$. These conditions suffice. A zero-sum quadruple projects to one quotient element four times, two quotient elements twice each, or all four quotient elements once.

When generating $B$ or $C$, a necessary further test uses the maximality of $M$. For each nonzero character on the low nine-space, the larger halves of $A$ and that layer can be aligned in an affine nine-space. Their sizes must sum to at most $M$. This condition is invariant under translation. The largest layer has $k\ge\lceil(49-M)/3\rceil$. Failure of individual feasibility at a size excludes every larger size by deletion. For each feasible $k$ examine all $l\le k$ with $2l\ge49-M-k$, and put $m=49-M-k-l$.

Two implementations perform these terminal checks:

- The first generator translates an endpoint of a numerically smallest pair XOR to zero. One of its two endpoint translations has the least possible third coordinate, giving the orientation used by the search. The first checker indexes layer shapes by internal differences, computes the domain of $D$ with XOR-translated bitsets and exhausts additions while updating its difference set. [Generator](verification/sidon_layer_search.c) · [Completion checker](verification/sidon_two_cosets.c)
- The second generator chooses a character, translates the larger half of the layer to contain zero and retains a least translate of that half. It enumerates increasing coordinates and checks new differences directly. The second checker compares candidate shape pairs directly, computes the domain of $D$ by testing membership in translates of $A+B$, enumerates cliques for the fixed forbidden differences and checks the internal pair sums at their leaves. Its choice of translation representatives can give different raw pair counts. [Generator](verification/sidon_layer_independent.c) · [Completion checker](verification/sidon_third_check.c)

The case ledger records the exact coordinates tested, a SHA-256 digest of the canonically labeled graph, the single-layer size bound returned by the search and the number of compatible pairs of shapes examined. The verifier compares the **full canonical graphs** of the recorded and freshly generated catalogues before using a supplied ledger. Raw counts differ between implementations because their translation conventions can enumerate different representatives. A compatible pair here passes the internal-difference check; each still requires a suitable third layer.

| Largest section | Classes exhausted by each checker | Compatible pairs in first search | Compatible pairs in second search | 49-point completions |
|---:|---:|---:|---:|---:|
| 20 | 846 | 6,633 | 10,857 | 0 |
| 21 | 695 | 1,158,880 | 1,720,899 | 0 |
| 22 | 124 | 2,590,332 | 1,976,935 | 0 |
| 23 | 8 | 3 | 2 | 0 |
| 24 | 1 | 0 | 0 | 0 |

Since every hypothetical 49-point set must have a largest section in this table, these exclusions prove the upper bound of 48. [Case ledger](verification/sidon_eleven_cases.tsv)

## 4. Lower-bound witness and coding interpretation

The explicit 48-point set includes zero and all eleven binary unit vectors. Direct enumeration gives 1,128 distinct nonzero pair XORs, one for each unordered pair. Both completion implementations were also given a 21-point section of the known example and recovered 48-point completions checked against the same count. [Witness](verification/sidon_neighborhood.py)

After translation to include zero, the other points of a Sidon set give binary parity-check columns with no dependence of weight at most four. A hypothetical 49-point set would have affine dimension eleven, since its 1,176 distinct nonzero pair XORs exceed the 1,023 available in ten dimensions. Conversely, the parity-check columns of a code with minimum distance at least five, together with zero, are Sidon. To obtain a binary linear code with parameters $[48,37,4]$, append the column 7 to the 47 nonzero columns of the 48-point witness. The eleven unit columns give rank eleven. The column 7 is absent from the 1,128 pair XORs, so the code has no dependence of weight at most three. The four columns 1, 2, 4 and 7 give a dependence of weight four.

A standalone check of the lower bound is

```python
from itertools import combinations

points = (
    0, 1, 2, 4, 8, 16, 32, 54, 64, 121, 128, 151, 171, 256,
    341, 390, 421, 504, 512, 596, 686, 688, 743, 744, 787, 826,
    911, 972, 985, 994, 1024, 1075, 1135, 1353, 1366, 1388, 1420,
    1491, 1548, 1574, 1597, 1656, 1738, 1778, 1822, 1872, 1938, 2029,
)
sums = {a ^ b for a, b in combinations(points, 2)}
assert len(points) == len(set(points)) == 48
assert all(0 <= x < 2048 for x in points)
assert len(sums) == 1128 and 0 not in sums and 7 not in sums
```

## Reproduction

The recorded run used Python 3.14.4, GCC 15.2.0 and nauty 2.9.3 in sparse canonical-labeling mode. With Python 3, a GCC- or Clang-compatible C compiler, and `nauty-labelg` on the path, run

```sh
cd verification
python3 verify_sidon_eleven.py --jobs 4 --cases sidon_eleven_cases.tsv
```

The verifier rebuilds the catalogues, checks the 48-point controls, reruns both implementations, and compares the per-class counts to the ledger. The ledger digests use the nauty version and mode above. Omitting `--cases` runs the search on the freshly generated representatives without requiring identical historical digests. Use Python with assertions enabled. This is a computational proof checked locally. Independent external reproduction and peer review are outstanding. [Verifier](verification/verify_sidon_eleven.py)
