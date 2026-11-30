"""Run a layer enumerator and a completion checker on one nine-dimensional section."""
from contextlib import nullcontext
from itertools import combinations
from subprocess import PIPE, Popen, check_output
from tempfile import TemporaryFile
from threading import Lock


_large_case = Lock()


def write_group(stream, command, base, size):
    # The checker reads a group size before its rows. Backfill that count so
    # even the largest lists can pass through a file without being held in RAM.
    header = stream.tell()
    stream.write(f'{size} {0:020d}\n'.encode())
    count = 0
    exhausted = False
    with Popen(command, stdin=PIPE, stdout=PIPE) as child:
        child.stdin.write(base)
        child.stdin.close()
        for row in child.stdout:
            if exhausted:
                raise ValueError("Unexpected data after layer search completion")
            if row == b'exhausted\n':
                exhausted = True
            else:
                stream.write(row)
                count += 1
        if child.wait() != 0 or not exhausted:
            raise RuntimeError("Layer enumeration did not finish")
    end = stream.tell()
    stream.seek(header)
    stream.write(f'{size} {count:020d}\n'.encode())
    stream.seek(end)


def complete(base, layer_solver, join_solver, target, section_cap=None):
    data = ' '.join(map(str,base)).encode()
    remainder = target-len(base)
    first = (remainder+2)//3
    cap_args = ['--cap',str(section_cap)] if section_cap else []
    for k in range(first,17):
        if check_output([layer_solver,str(k),'9',*cap_args],input=data).strip() == b'exhausted':
            break
    else:
        raise ValueError("Increase the supported shape size")
    maximum = k-1
    smallest = (remainder-maximum+1)//2
    # Two large incidence tables can exceed a small machine's available RAM.
    guard = _large_case if maximum >= first and smallest <= 8 else nullcontext()
    with guard, TemporaryFile() as request:
        request.write(f'{len(base)}\n'.encode()+data+b'\n')
        for size in range(smallest, maximum+1):
            write_group(request,[layer_solver,str(size),'9',*cap_args,'--all'],data,size)
        request.write(b'0\n')
        request.seek(0)
        answer = check_output([join_solver,str(target)],stdin=request).decode().split()
    if answer[0] == 'solution':
        full = list(map(int,answer[1:]))
        assert len(full) == len(set(full)) == target
        assert all(0 <= x < 2048 for x in full)
        assert len({x ^ y for x,y in combinations(full,2)}) == target*(target-1)//2
        return full, maximum, 0
    assert len(answer) == 2 and answer[0] == 'exhausted'
    return None, maximum, int(answer[1])
