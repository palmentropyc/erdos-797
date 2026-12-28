"""Computes the acyclic chromatic number a(G) of complements of powers of cycles from the definition.
Vertices are coloured one after the other (first use of colours in order); a partial colouring is dropped as soon as
two colour classes induce a cycle, or when the number of colours already exceeds the limit. No statement of PROOF.md is used.
Standard library only. Exits with status 1 on any mismatch."""
import sys, time

def cycle_power(n, k):
    return [{(v + s) % n for s in range(-k, k + 1)} - {v} for v in range(n)]

def complement(adj):
    n = len(adj)
    return [set(range(n)) - adj[v] - {v} for v in range(n)]

def closes_cycle(G, v, mine, other):
    """v has just joined class `mine`; is there a cycle through v inside mine + other?"""
    nb = [u for u in other if u in G[v]]
    if len(nb) < 2:
        return False
    owner = {}
    for start in nb:                      # components of (mine + other) - v
        if start in owner:
            return True
        owner[start] = start
        stack = [(start, True)]           # True: vertex of `other`
        while stack:
            x, in_other = stack.pop()
            for y in (mine if in_other else other):
                if y != v and y in G[x] and y not in owner:
                    owner[y] = start
                    stack.append((y, not in_other))
    return False

def colouring(G, limit, deadline):
    """an acyclic colouring with at most `limit` colours, or None"""
    n = len(G)
    order = [0]                           # vertices far apart in the list are often adjacent; keep natural order
    order = list(range(n))
    classes = []
    def rec(i):
        if time.time() > deadline:
            raise TimeoutError
        if i == n:
            return True
        v = order[i]
        for c in classes:
            if any(u in G[v] for u in c):
                continue
            c.append(v)
            if not any(closes_cycle(G, v, c, d) for d in classes if d is not c) and rec(i + 1):
                return True
            c.pop()
        if len(classes) < limit:
            classes.append([v])
            if rec(i + 1):
                return True
            classes.pop()
        return False
    return [list(c) for c in classes] if rec(0) else None

def is_acyclic_colouring(G, classes):
    """independent test: proper, a partition, and every two classes induce a forest (vertices - edges = components)"""
    n = len(G)
    if sorted(x for c in classes for x in c) != list(range(n)):
        return False
    for c in classes:
        if any(y in G[x] for x in c for y in c):
            return False
    for i, c in enumerate(classes):
        for d in classes[:i]:
            verts = c + d
            edges = sum(1 for x in c for y in d if y in G[x])
            left, comps = set(verts), 0
            while left:
                comps += 1
                stack = [left.pop()]
                while stack:
                    x = stack.pop()
                    new = left & G[x]
                    left -= new
                    stack.extend(new)
            if len(verts) - edges != comps:
                return False
    return True

def girth(A):
    best = len(A) + 1
    for s in range(len(A)):
        dist, parent, queue = {s: 0}, {s: None}, [s]
        for x in queue:
            for y in A[x]:
                if y not in dist:
                    dist[y], parent[y] = dist[x] + 1, x
                    queue.append(y)
                elif parent[x] != y:
                    best = min(best, dist[x] + dist[y] + 1)
    return best

def acyclic_number(G, start, seconds):
    t = time.time() + seconds
    q = start
    col = colouring(G, q, t)
    if col is None:
        while col is None:
            q += 1
            col = colouring(G, q, t)
        low = True
    else:
        low = False
    if not is_acyclic_colouring(G, col):
        raise ValueError('wrong colouring')
    if low:
        return q
    while q > 1:
        c2 = colouring(G, q - 1, t)
        if c2 is None:
            return q
        q -= 1
    return q

def main():
    ok = True
    def check(name, G, expected, start):
        nonlocal ok
        d = max(len(x) for x in G)
        a = acyclic_number(G, start, 600)
        good = a == expected
        ok &= good
        print('%-28s vertices %2d  maximum degree %2d  a = %2d  expected %2d  degree+1 = %2d  %s'
              % (name, len(G), d, a, expected, d + 1, 'ok' if good else 'MISMATCH'), flush=True)
    # controls with known values: cycle, complete graph, K_{3,3}, octahedron, the cube (a(Q3) = 4)
    def graph(n, E):
        A = [set() for _ in range(n)]
        for u, v in E:
            A[u].add(v); A[v].add(u)
        return A
    check('control C_7', graph(7, [(i, (i + 1) % 7) for i in range(7)]), 3, 2)
    check('control K_6', graph(6, [(i, j) for i in range(6) for j in range(i)]), 6, 5)
    check('control K_{3,3}', graph(6, [(i, 3 + j) for i in range(3) for j in range(3)]), 4, 3)
    check('control octahedron', graph(6, [(i, j) for i in range(6) for j in range(i) if i - j != 3]), 5, 4)
    check('control cube', graph(8, [(i, i ^ b) for i in range(8) for b in (1, 2, 4) if i < i ^ b]), 4, 3)
    # the McGee graph: cubic, girth 7, LCF notation [12,7,-7]^8; its complement needs 24-2 colours
    M = graph(24, [(i, (i + 1) % 24) for i in range(24)] + [(i, (i + (12, 7, -7)[i % 3]) % 24) for i in range(24)])
    if any(len(x) != 3 for x in M) or girth(M) != 7:
        raise ValueError('wrong McGee graph')
    check('McGee graph complement', complement(M), 22, 21)
    # n = 5k+1: a(complement of C_n^k) = n-k-2
    for k in (1, 2, 3, 4):
        check('C_%d^%d complement (5k+1)' % (5 * k + 1, k), complement(cycle_power(5 * k + 1, k)), 4 * k - 1, 4 * k - 2)
    # the theorem: a(complement of C_n^k) = n-k-1 for n >= 5k+2
    for k, top in ((1, 14), (2, 18), (3, 18), (4, 22)):
        for n in range(5 * k + 2, top + 1):
            check('C_%d^%d complement' % (n, k), complement(cycle_power(n, k)), n - k - 1, n - k - 2)
    print('verify: OK' if ok else 'verify: FAILED')
    return 0 if ok else 1

if __name__ == '__main__':
    sys.exit(main())
