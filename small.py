"""All r-regular graphs on at most 12 vertices for r = 5, 6 and all 7-regular graphs on 12 vertices (data/, from nauty geng).
Looks for an acyclic (r+1)-colouring of each graph with the routine of verify.py; each colouring found is tested from the definition.
Expected: always one for r = 5 and r = 6; exactly one graph without for r = 7, and it is the complement of the square of C_12.
Standard library only. Exits with status 1 on any mismatch."""
import os, sys, time
from verify import colouring, is_acyclic_colouring, cycle_power, complement

HERE = os.path.dirname(os.path.abspath(__file__))
COUNT = {(5, 8): 3, (5, 10): 60, (5, 12): 7849, (6, 7): 1, (6, 8): 1, (6, 9): 4, (6, 10): 21, (6, 11): 266, (6, 12): 7849, (7, 12): 1547}

def decode(s):
    n = ord(s[0]) - 63
    bits = [(ord(ch) - 63) >> (5 - i) & 1 for ch in s[1:] for i in range(6)]
    A = [set() for _ in range(n)]
    k = 0
    for y in range(1, n):
        for x in range(y):
            if bits[k]:
                A[x].add(y); A[y].add(x)
            k += 1
    return A

def isomorphic(A, B):
    n = len(A)
    def rec(m):
        i = len(m)
        if i == n:
            return True
        return any(v not in m and len(A[i]) == len(B[v]) and all((j in A[i]) == (m[j] in B[v]) for j in range(i)) and rec(m + [v]) for v in range(n))
    return rec([])

def main():
    ok = True
    for (r, n), count in sorted(COUNT.items()):
        lines = open(os.path.join(HERE, 'data', 'r%d_%d.g6' % (r, n))).read().split()
        without = []
        for s in lines:
            G = decode(s)
            if len(G) != n or any(len(x) != r for x in G):
                print('bad graph', s); return 1
            c = colouring(G, r + 1, time.time() + 300)
            if c is None:
                without.append(G)
            elif len(c) > r + 1 or not is_acyclic_colouring(G, c):
                print('wrong colouring', s); return 1
        good = len(lines) == len(set(lines)) == count and len(without) == (1 if r == 7 else 0)
        if r == 7 and good:
            good = isomorphic(without[0], complement(cycle_power(12, 2)))
        ok &= good
        print('%d-regular, %2d vertices: %5d graphs, without an acyclic %d-colouring: %d  %s' % (r, n, len(lines), r + 1, len(without), 'ok' if good else 'MISMATCH'), flush=True)
    print('small: OK' if ok else 'small: FAILED')
    return 0 if ok else 1

if __name__ == '__main__':
    sys.exit(main())
