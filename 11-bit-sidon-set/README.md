# The largest Sidon set in 11 bits

How many 11-bit strings can you pick if every pair must have a different XOR? A set of 48 was already known. Our proposed proof rules out 49. It reduces the problem to 1,674 cases, and two search programs checked every case.

Lean checks the 48-point example and several steps of the upper bound. The full upper bound depends on the exhaustive search. Independent review is still open.

[Proposed proof and 48-point example](sidon_dimension_eleven.md) · [Case data](verification/sidon_eleven_cases.tsv) · [Data roots](ROOTS.txt) · [Recorded search output](verification/replay.log)

## Check it

From the `verification` folder, run `python3 check_data.py` to recompute the ledger hash and its Merkle root. The leaves are the TSV rows in file order, excluding the header and line endings. The tree uses RFC 6962 leaf and node prefixes. Run `python3 check_orbits.py` to check the supplied affine maps.

For the full replay on Linux, put Lean 4.8.0, Python 3.10 or later, GNU sha256sum, a C compiler named cc, and nauty 2.9.3's nauty-labelg on PATH. Run `sh verify.sh`. The final line should read `All section classes exhausted; maximum size 48.`

## What Lean covers

- [Sidon11](verification/Sidon11.lean) checks the witness, its maximality under single-point additions, a general bound of 64, and the reduction to 49.
- [SectionBounds](verification/SectionBounds.lean) checks the section bounds given the moment and parity hypotheses derived in the paper.
- [Geometry](verification/Geometry.lean) and [Layers](verification/Layers.lean) check the coordinate changes and collision tests.
- [Class24](verification/Class24.lean) checks the unique 24-point section. Its finite clique calculation uses Lean’s native evaluator.
