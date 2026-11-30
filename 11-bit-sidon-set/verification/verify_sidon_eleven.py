"""Reproduce the lower bound, section classification and exhaustive completion tests."""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from sidon_neighborhood import POINTS
from sidon_coset_completion import complete
from sidon_direct_catalogue import canonical, catalogue


ROOT = Path(__file__).resolve().parent
SOURCES = (
    'sidon_layer_search', 'sidon_two_cosets',
    'sidon_layer_independent', 'sidon_third_check',
)


def check_control(binaries):
    diffs = {a ^ b for a, b in combinations(POINTS, 2)}
    assert len(POINTS) == len(set(POINTS)) == 48 and len(diffs) == 1128
    assert 0 not in diffs and all(0 <= x < 2048 for x in POINTS)
    assert all(1 << i in POINTS for i in range(11)) and 7 not in diffs
    # This is a nine-dimensional section of the 48-point control in affine
    # coordinates. Check each solver's ability to build a full 48-point set.
    base = [0,4,8,15,28,32,64,99,106,128,172,197,242,244,256,269,283,336,346,395,433]
    for layer, join in [('sidon_layer_search','sidon_two_cosets'),
                        ('sidon_layer_independent','sidon_third_check')]:
        witness, _, _ = complete(base, binaries[layer], binaries[join], 48, 21)
        assert witness is not None
        assert len({a ^ b for a, b in combinations(witness, 2)}) == 1128
    print("48-point witness and both reconstruction controls verified", flush=True)


def largest_half(points):
    size = len(points)
    largest = 0
    for u in range(1,512):
        ones = sum((u & x).bit_count()%2 for x in points)
        largest = max(largest,ones,size-ones)
    return largest


def moments(size,space):
    return space*size-size**2, space*(3*size**2-2*size)-size**4


def load_cases(path):
    grouped = defaultdict(list)
    with path.open() as stream:
        for entry in csv.DictReader(stream, delimiter='\t'):
            n = int(entry['size'])
            points = tuple(map(int,entry['tested_coordinates'].split()))
            assert len(points) == len(set(points)) == n
            assert all(0 <= x < 512 for x in points)
            grouped[n].append((points,entry))
    assert set(grouped) == set(range(20,25))
    return grouped


def keys(points, labelg):
    result = []
    for start in range(0,len(points),128):
        result.extend(canonical(points[start:start+128],9,labelg))
    assert len(result) == len(set(result))
    return result


def verify(args, temp):
    if not __debug__:
        raise RuntimeError("Run Python with assertions enabled")
    if args.binaries:
        bins = {name: str((args.binaries/name).resolve()) for name in SOURCES}
    else:
        bins = {}
        for name in SOURCES:
            binary = temp/name
            subprocess.run([args.cc, '-O3', str(ROOT/(name+'.c')), '-o', binary], check=True)
            bins[name] = str(binary)
    check_control(bins)
    m2,m4 = moments(49,2048)
    assert m4 > 81*m2
    m2,m4 = moments(30,1024)
    assert 64*m2-m4 == 15120 < 511*240
    eight = catalogue(8,args.labelg)
    assert max(eight) == 18
    nine = catalogue(9,args.labelg)
    assert max(nine) == 24
    ledger = load_cases(args.cases) if args.cases else None
    for n, expected, eligible in [(24,1,1),(23,8,8),(22,127,124),(21,738,695),(20,1681,846)]:
        assert len(nine[n]) == expected
        reps = []
        for base in nine[n]:
            b = largest_half(base)
            if b + 7*(n-b) >= 49:
                reps.append(base)
        assert len(reps) == eligible
        if ledger is not None:
            generated_keys = keys(reps,args.labelg)
            reps = [points for points,entry in ledger[n]]
            supplied_keys = keys(reps,args.labelg)
            assert set(supplied_keys) == set(generated_keys)
            for key, (_,entry) in zip(supplied_keys,ledger[n]):
                assert sha256(key).hexdigest() == entry['affine_class_sha256']
        print("largest section",n,"eligible classes",len(reps),flush=True)
        for layer, join in [('sidon_layer_search','sidon_two_cosets'),
                            ('sidon_layer_independent','sidon_third_check')]:
            total = 0
            counts = Counter()
            def check_base(base):
                assert len(base) == n
                assert len({a ^ b for a, b in combinations(base,2)}) == n*(n-1)//2
                return complete(base,bins[layer],bins[join],49,n)

            with ThreadPoolExecutor(max_workers=args.jobs) as pool:
                for index, (witness, max_size, pairs) in enumerate(pool.map(check_base,reps)):
                    if witness:
                        print("Verified 49-point construction", witness)
                        return
                    if ledger is not None:
                        entry = ledger[n][index][1]
                        column = 'first_joins' if layer=='sidon_layer_search' else 'second_joins'
                        assert (max_size,pairs) == (int(entry['single_layer_upper_bound']),int(entry[column]))
                    total += pairs
                    counts[max_size] += 1
                    if (index+1) % 100 == 0:
                        print(n, layer, index+1, "classes tested", flush=True)
            print(n, layer, "classes", len(reps), "pairs", total,
                  "layer-size bounds", sorted(counts.items()), flush=True)
    print("All section classes exhausted; maximum size 48.")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--labelg', default='nauty-labelg')
    parser.add_argument('--cc', default='cc')
    parser.add_argument('--jobs',type=int,default=1,help='Number of section checks to run concurrently')
    parser.add_argument('--cases',type=Path,help='Verify equivalent tested representatives and their recorded counts')
    parser.add_argument('--binaries', type=Path, help='Use executables named after the four C source files')
    with TemporaryDirectory() as work:
        verify(parser.parse_args(), Path(work))
