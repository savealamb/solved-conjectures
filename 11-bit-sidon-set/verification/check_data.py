"""Identify the published case ledger and check the independently readable data."""
import csv
import hashlib
import io
from collections import Counter
from itertools import combinations
from pathlib import Path

LEDGER = Path(__file__).with_name("sidon_eleven_cases.tsv")
EXPECTED_SHA = "b41a46b5ce6a1dd83d32fe1b490a55e24ef299708bc012c9915ce3994d935678"
EXPECTED_MERKLE = "1dae0e2469cacd8ffa5fa096875d69905dd524e558a35a216510c858b8b032a5"
EXPECTED_CLASSES = {20: 846, 21: 695, 22: 124, 23: 8, 24: 1}


def merkle_root(rows):
    """RFC 6962 tree shape and prefixes. Leaves are exact TSV row bytes without LF."""
    if len(rows) == 1:
        return hashlib.sha256(b"\x00" + rows[0]).digest()
    split = 1 << ((len(rows) - 1).bit_length() - 1)
    return hashlib.sha256(
        b"\x01" + merkle_root(rows[:split]) + merkle_root(rows[split:])
    ).digest()


def check(path):
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != EXPECTED_SHA:
        raise ValueError("Case ledger differs from the published bytes")
    _, *lines = raw.removesuffix(b"\n").split(b"\n")
    entries = list(csv.DictReader(io.StringIO(raw.decode("ascii")), delimiter="\t"))
    classes = Counter()
    seen = set()
    for row in entries:
        points = tuple(map(int, row["tested_coordinates"].split()))
        n = int(row["size"])
        differences = {x ^ y for x, y in combinations(points, 2)}
        if (len(points) != n or not all(0 <= x < 512 for x in points)
                or 0 in differences or len(differences) != n*(n-1)//2):
            raise ValueError(f"Invalid section: {points}")
        digest = row["affine_class_sha256"]
        if digest in seen:
            raise ValueError(f"Repeated class key: {digest}")
        seen.add(digest)
        # Enumerate both halves for each of the 511 possible hyperplane normals.
        half = max(max(ones, n-ones) for u in range(1,512)
                   for ones in [sum((x & u).bit_count() % 2 for x in points)])
        if half + 7*(n-half) < 49:
            raise ValueError(f"Ineligible section: {points}")
        classes[n] += 1
    if classes != EXPECTED_CLASSES or len(lines) != 1674:
        raise ValueError(f"Unexpected section counts: {classes}")
    root = merkle_root(lines).hex()
    if root != EXPECTED_MERKLE:
        raise ValueError("Merkle root differs from the published value")
    print("Validated section rows:", len(lines))
    print("Ledger SHA-256:", EXPECTED_SHA)
    print("Row Merkle root:", root)


if __name__ == "__main__":
    check(LEDGER)
