// Reads graphs G in graph6 format (at most 16 vertices) and looks for an acyclic colouring of each with at most q colours.
// Colour classes of size >= 2 are cliques of the complement H; two of them fit together if the G-edges between them form a forest.
// Every colouring found is checked again from the definition with union-find. Graphs without such a colouring are printed.
// usage: regular q < graphs      exit status 1 if a check fails
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std;
typedef uint32_t u32;
static int n, need; static u32 G[32], H[32];
static vector<vector<u32>> starting; static vector<u32> family;
static bool forest(u32 a, u32 b) { // is G[a u b] (edges between a and b only) a forest: edges = vertices - components
  int v = __builtin_popcount(a | b), e = 0, comps = 0;
  for (u32 t = a; t; t &= t - 1) e += __builtin_popcount(b & G[__builtin_ctz(t)]);
  for (u32 left = a | b; left; comps++) {
    u32 queue = left & -left, seen = queue;
    while (queue) { int x = __builtin_ctz(queue); queue &= queue - 1; u32 nb = ((a >> x & 1) ? b : a) & G[x] & ~seen; seen |= nb; queue |= nb; }
    left &= ~seen;
  }
  return e == v - comps;
}
static bool search(u32 rest, int saved) {
  if (saved >= need) return true;
  int r = __builtin_popcount(rest);
  if (r < 2 || saved + r - 1 < need) return false;
  int x = __builtin_ctz(rest);
  for (u32 c : starting[x]) {
    if (c & ~rest) continue;
    bool ok = true;
    for (u32 f : family) if (!forest(f, c)) { ok = false; break; }
    if (!ok) continue;
    family.push_back(c);
    if (search(rest & ~c, saved + __builtin_popcount(c) - 1)) return true;
    family.pop_back();
  }
  return search(rest & (rest - 1), saved);
}
static void extend(int first, u32 c, u32 cand) {
  while (cand) { int x = __builtin_ctz(cand); cand &= cand - 1; starting[first].push_back(c | 1u << x); extend(first, c | 1u << x, cand & H[x]); }
}
static int find(int *p, int x) { while (p[x] != x) x = p[x]; return x; }
static bool verify(int q) { // from the definition: at most q colours, proper, no cycle in two colours
  int col[32], used = 0;
  for (int v = 0; v < n; v++) col[v] = -1;
  for (u32 c : family) { for (int v = 0; v < n; v++) if (c >> v & 1) { if (col[v] >= 0) return false; col[v] = used; } used++; }
  for (int v = 0; v < n; v++) if (col[v] < 0) col[v] = used++;
  if (used > q) return false;
  for (int a = 0; a < used; a++) for (int b = a; b < used; b++) {
    int p[32]; for (int v = 0; v < n; v++) p[v] = v;
    for (int u = 0; u < n; u++) for (int v = 0; v < u; v++) if (G[u] >> v & 1) {
      if (!((col[u] == a && col[v] == b) || (col[u] == b && col[v] == a))) continue;
      if (a == b) return false;
      int x = find(p, u), y = find(p, v); if (x == y) return false; p[x] = y;
    }
  }
  return true;
}
int main(int argc, char **argv) {
  if (argc != 2) return 2;
  int q = atoi(argv[1]); char s[256]; long total = 0, without = 0;
  while (fgets(s, sizeof s, stdin)) {
    s[strcspn(s, "\n")] = 0; n = s[0] - 63; if (n < 1 || n > 16) { puts("bad input"); return 1; }
    memset(G, 0, sizeof G); int k = 0;
    for (int y = 1; y < n; y++) for (int x = 0; x < y; x++, k++) if ((s[1 + k / 6] - 63) >> (5 - k % 6) & 1) { G[x] |= 1u << y; G[y] |= 1u << x; }
    u32 all = (1u << n) - 1; for (int v = 0; v < n; v++) H[v] = all & ~G[v] & ~(1u << v);
    starting.assign(n, vector<u32>()); for (int v = 0; v < n; v++) { extend(v, 1u << v, H[v] & ~((2u << v) - 1)); reverse(starting[v].begin(), starting[v].end()); }
    family.clear(); need = n - q; total++;
    if (need <= 0 || search(all, 0)) { if (!verify(q)) { printf("CHECK FAILED %s\n", s); return 1; } }
    else { without++; printf("no acyclic %d-colouring: %s\n", q, s); }
  }
  printf("graphs %ld, without an acyclic %d-colouring %ld\n", total, q, without);
  return 0;
}
