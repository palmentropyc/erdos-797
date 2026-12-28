// Is a(G) <= D+1 for every graph G with n <= 11 vertices and maximum degree D?  Input: the complements H in graph6 format (geng).
// Let d = n-1-D be the minimum degree of H. One needs an acyclic colouring of G with n-d colours, that is, a family of disjoint cliques Q of H with
// sum(|Q|-1) >= d such that the G-edges between any two of them form a forest.
// Deleting from H an edge between two vertices of degree > d keeps d and only adds an edge to G, so a(G) does not decrease. Hence it is enough
// to test the graphs H in which the vertices of degree > d are pairwise non-adjacent; the others are counted and skipped.
// Every colouring found is checked again from the definition. usage: smallest d < graphs      (graphs with minimum degree different from d are skipped)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;
typedef unsigned u32;
static int n, need; static u32 G[16], H[16];
static u32 fam[16]; static int size_;
static bool forest(u32 a, u32 b) {            // delete vertices of degree <= 1 until nothing is left or a cycle remains
  u32 all = a | b; bool change = true;
  while (change && all) {
    change = false;
    for (u32 t = all; t; t &= t - 1) { int v = __builtin_ctz(t); u32 nb = G[v] & all & ((a >> v & 1) ? b : a); if (!(nb & (nb - 1))) { all &= ~(1u << v); change = true; } }
  }
  return !all;
}
static bool rec(u32 rest, int got);
static bool grow(u32 q, u32 cand, u32 rest, int got) {   // q: clique with smallest vertex fixed; try to extend it first
  while (cand) {
    int v = __builtin_ctz(cand); cand &= cand - 1; u32 c = q | 1u << v;
    if (grow(c, cand & H[v], rest, got)) return true;
    bool ok = true; for (int i = 0; i < size_ && ok; i++) ok = forest(fam[i], c);
    if (!ok) continue;
    fam[size_++] = c; if (rec(rest & ~c, got + __builtin_popcount(c) - 1)) return true; size_--;
  }
  return false;
}
static bool rec(u32 rest, int got) {
  if (got >= need) return true;
  if (__builtin_popcount(rest) - 1 < need - got) return false;
  int v = __builtin_ctz(rest); u32 r = rest & (rest - 1);
  return grow(1u << v, H[v] & r, rest, got) || rec(r, got);
}
static bool verify(int colours) {             // from the definition
  int col[16], used = 0; memset(col, -1, sizeof col);
  for (int i = 0; i < size_; i++, used++) for (int v = 0; v < n; v++) if (fam[i] >> v & 1) { if (col[v] >= 0) return false; col[v] = used; }
  for (int v = 0; v < n; v++) if (col[v] < 0) col[v] = used++;
  if (used > colours) return false;
  for (int a = 0; a < used; a++) for (int b = 0; b <= a; b++) {
    int p[16]; for (int v = 0; v < n; v++) p[v] = v;
    for (int u = 0; u < n; u++) for (int v = 0; v < u; v++) if ((G[u] >> v & 1) && ((col[u] == a && col[v] == b) || (col[u] == b && col[v] == a))) {
      if (a == b) return false;
      int x = u, y = v; while (p[x] != x) x = p[x]; while (p[y] != y) y = p[y];
      if (x == y) return false; p[x] = y;
    }
  }
  return true;
}
int main(int argc, char **argv) {
  if (argc != 2) return 2;
  int d = atoi(argv[1]); char s[64]; long total = 0, other = 0, reducible = 0, tested = 0, bad = 0;
  while (fgets(s, sizeof s, stdin)) {
    n = s[0] - 63; if (n < 1 || n > 15) { puts("bad input"); return 1; }
    memset(H, 0, sizeof H); int k = 0; total++;
    for (int y = 1; y < n; y++) for (int x = 0; x < y; x++, k++) if ((s[1 + k / 6] - 63) >> (5 - k % 6) & 1) { H[x] |= 1u << y; H[y] |= 1u << x; }
    int m = 99; for (int v = 0; v < n; v++) { int e = __builtin_popcount(H[v]); if (e < m) m = e; }
    if (m != d) { other++; continue; }
    u32 high = 0; for (int v = 0; v < n; v++) if (__builtin_popcount(H[v]) > d) high |= 1u << v;
    bool red = false; for (u32 t = high; t; t &= t - 1) if (H[__builtin_ctz(t)] & high) red = true;
    if (red) { reducible++; continue; }
    u32 all = (1u << n) - 1; for (int v = 0; v < n; v++) G[v] = all & ~H[v] & ~(1u << v);
    need = d; size_ = 0; tested++;
    if (!rec(all, 0)) { bad++; s[strcspn(s, "\n")] = 0; printf("no acyclic (D+1)-colouring, complement: %s\n", s); }
    else if (!verify(n - d)) { puts("CHECK FAILED"); return 1; }
  }
  printf("minimum degree %d: read %ld, other minimum degree %ld, reducible %ld, tested %ld, without an acyclic (D+1)-colouring %ld\n", d, total, other, reducible, tested, bad);
  return 0;
}
