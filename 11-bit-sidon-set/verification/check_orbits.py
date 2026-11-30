"""Check that catalogue pruning loses no spanning section, without trusting graph isomorphism.

In each dimension start with an affine basis. For each possible one-point
extension the certificate supplies an origin and a basis of directions. Rebuild
the invertible affine map and retain its actual image. Two branches are merged
only when these explicitly mapped point sets are identical.
"""
import csv
import gzip
from itertools import combinations
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def image(points, dim, certificates):
    row = certificates.readline()
    if not row:
        raise ValueError("Missing affine map")
    origin, *directions = map(int, row.split())
    if len(directions) != dim or origin not in points:
        raise ValueError("Invalid affine frame")
    # forward[i] gives the old coordinate of new point i; invert it explicitly.
    forward = [origin]
    for vector in directions:
        if not 0 < vector < 1 << dim:
            raise ValueError("Invalid basis vector")
        forward.extend([x ^ vector for x in forward])
    inverse = {x: i for i, x in enumerate(forward)}
    if len(inverse) != 1 << dim:
        raise ValueError("Singular affine map")
    return tuple(sorted(inverse[x] for x in points))


def audit(certificates):
    eligible = set()
    extensions = 0
    for dim in (8, 9):
        parents = {(0, *(1 << i for i in range(dim)))}
        largest = dim + 1
        while parents:
            children = set()
            for points in sorted(parents):
                differences = {x ^ y for x, y in combinations(points, 2)}
                if len(differences) != len(points)*(len(points)-1)//2:
                    raise ValueError("Invalid parent")
                # Existing pair sums are unique. New sums x^p are mutually
                # distinct, so a collision occurs iff some x^p is already used.
                used = set(points)
                for x in range(1 << dim):
                    if x in used or any(x ^ p in differences for p in points):
                        continue
                    children.add(image((*points, x), dim, certificates))
                    extensions += 1
            if children:
                largest += 1
            if dim == 9 and children and largest >= 20:
                for points in children:
                    half = max(max(ones, largest-ones) for u in range(1,512)
                               for ones in [sum((x & u).bit_count() % 2 for x in points)])
                    if 49 <= half + 7*(largest-half):
                        eligible.add(points)
            parents = children
        if largest != {8: 18, 9: 24}[dim]:
            raise ValueError(f"Unexpected largest spanning section in dimension {dim}")
    with (ROOT / "sidon_eleven_cases.tsv").open() as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    represented = {image(tuple(map(int,r["tested_coordinates"].split())), 9, certificates)
                   for r in rows}
    if len(rows) != 1674 or represented != eligible or len(represented) != len(rows):
        raise ValueError("Ledger does not match the independently reconstructed cover")
    if certificates.readline():
        raise ValueError("Unused affine maps")
    print(f"Verified {extensions} extension maps and {len(rows)} ledger maps.")
    print("Every eligible section is represented in the ledger.")


if __name__ == "__main__":
    with gzip.open(ROOT / "affine-maps.txt.gz", "rt", encoding="ascii") as certificates:
        audit(certificates)
