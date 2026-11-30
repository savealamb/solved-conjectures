"""Verify the six-deletion neighborhood of the Code Tables [47,36,5] construction."""
from collections import Counter, defaultdict
from itertools import combinations, product

# Zero and parity-check columns, encoded as unsigned eleven-bit integers.
POINTS = (
    0, 1, 2, 4, 8, 16, 32, 54, 64, 121, 128, 151, 171, 256,
    341, 390, 421, 504, 512, 596, 686, 688, 743, 744, 787, 826, 911,
    972, 985, 994, 1024, 1075, 1135, 1353, 1366, 1388, 1420, 1491,
    1548, 1574, 1597, 1656, 1738, 1778, 1822, 1872, 1938, 2029,
)


def main():
    assert len({a ^ b for a, b in combinations(POINTS, 2)}) == 1128
    blockers = defaultdict(list)
    for i, j, k in combinations(range(len(POINTS)), 3):
        blockers[POINTS[i] ^ POINTS[j] ^ POINTS[k]].append((i, j, k))
    assert set(blockers) == set(range(2048)) - set(POINTS)
    print("Triple counts:", sorted(Counter(map(len, blockers.values())).items()))

    # For each deletion mask, count individually admissible outside points.
    for size in (5, 6):
        totals = Counter()
        for triples in blockers.values():
            if len(triples) > size:
                continue
            assert len(set().union(*map(set, triples))) == 3 * len(triples)
            # Each outside point has five triples in this range. Choose one
            # deletion from each. A sixth deletion may hit any remaining point.
            assert len(triples) == 5
            masks = set()
            for hits in product(*triples):
                mask = sum(1 << i for i in hits)
                if size == 5:
                    masks.add(mask)
                else:
                    masks.update(mask | (1 << i) for i in range(48) if not mask >> i & 1)
            totals.update(masks)
        maximum = max(totals.values())
        mask = next(mask for mask, count in totals.items() if count == maximum)
        retained = [x for i, x in enumerate(POINTS) if not mask >> i & 1]
        sums = {a ^ b for a, b in combinations(retained, 2)}
        allowed = [x for x in range(2048) if x not in POINTS and
                   all((x ^ a) not in sums for a in retained)]
        assert len(allowed) == maximum
        print(size, "deletions:", sorted(Counter(totals.values()).items()),
              "witness:", sorted(set(POINTS) - set(retained)), allowed)
        # Check simultaneous compatibility for every mask at the upper bound.
        compatible = 0
        for deletion, count in totals.items():
            if count != maximum:
                continue
            base = [x for i, x in enumerate(POINTS) if not deletion >> i & 1]
            additions = [x for x, triples in blockers.items()
                         if len(triples) <= size and
                         all(any(deletion >> i & 1 for i in triple) for triple in triples)]
            assert len(additions) == count
            full = base + additions
            pairs = len(full) * (len(full) - 1) // 2
            if len({a ^ b for a, b in combinations(full, 2)}) == pairs:
                compatible += 1
                witness = (sorted(set(POINTS) - set(base)), additions)
        print("Simultaneously compatible at maximum:", compatible)
        if compatible:
            print("Verified exchange:", witness)
        else:
            assert any(len({a ^ b for a, b in combinations(retained + list(pair), 2)})
                       == (len(retained) + 2) * (len(retained) + 1) // 2
                       for pair in combinations(allowed, 2))


if __name__ == "__main__":
    main()
