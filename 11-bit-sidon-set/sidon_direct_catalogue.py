"""Build full-span affine Sidon catalogues by adjoining a point to an affine basis."""
import argparse
from itertools import combinations
from pathlib import Path
from subprocess import check_output


def graph(points, dim):
    """Encode affine evaluation words, using the lightest weights spanning the code."""
    k = len(points)
    ones = (1 << k)-1
    words = [0]
    for bit in range(dim):
        mask = sum(((x >> bit) & 1) << i for i,x in enumerate(points))
        words += [w ^ mask for w in words]
    words += [w ^ ones for w in words]
    by_weight = [[] for _ in range(k+1)]
    for w in words:
        if w:
            by_weight[w.bit_count()].append(w)
    basis = {}
    rows = []
    for group in by_weight:
        rows.extend(group)
        for w in group:
            while w and w.bit_length() in basis:
                w ^= basis[w.bit_length()]
            if w:
                basis[w.bit_length()] = w
        if len(basis)==dim+1:
            break
    assert len(basis)==dim+1
    n = k + len(rows)
    assert n < 4096
    header = bytes([63+n]) if n<63 else bytes([126,63,63+n//64,63+n%64])
    edges = bytearray((n*(n-1)//2+5)//6)
    for i,row in enumerate(rows,k):
        offset = i*(i-1)//2
        while row:
            bit = row & -row
            index = offset + bit.bit_length()-1
            edges[index//6] |= 32 >> (index%6)
            row ^= bit
    return header + bytes(63+b for b in edges)


def canonical(points, dim, labelg):
    k = len(points[0])
    assert all(len(p)==k for p in points)
    data = b'\n'.join(graph(p,dim) for p in points)+b'\n'
    keys = check_output([labelg,'-q','-S','-f'+'a'*k],input=data).splitlines()
    assert len(keys)==len(points)
    return keys


def augment(parents, dim, labelg):
    representatives = {}
    batch = []
    generated = 0

    def consume():
        for key, p in zip(canonical(batch,dim,labelg),batch):
            representatives.setdefault(key,p)
        batch.clear()

    for p in parents:
        forbidden = set(p)
        forbidden.update(a^b^c for a,b,c in combinations(p,3))
        for x in range(1 << dim):
            if x in forbidden:
                continue
            generated += 1
            batch.append((*p,x))
            if len(batch)==256:
                consume()
    if batch:
        consume()
    return list(representatives.values()), generated


def catalogue(dim, labelg, outdir=None):
    reps = [(0, *(1 << i for i in range(dim)))]
    result = {}
    for size in range(dim+2, (1 << dim)+1):
        reps, generated = augment(reps,dim,labelg)
        print("dimension",dim,"size",size,"extensions",generated,"classes",len(reps),flush=True)
        if outdir:
            with (outdir/f'catalogue-{dim}-{size}.txt').open('w') as out:
                for points in reps:
                    print(*points,file=out)
        if not reps:
            break
        result[size] = reps
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('dimension',type=int,choices=(8,9))
    parser.add_argument('labelg')
    parser.add_argument('output',type=Path)
    args = parser.parse_args()
    args.output.mkdir(exist_ok=True,parents=True)
    catalogue(args.dimension,args.labelg,args.output)
