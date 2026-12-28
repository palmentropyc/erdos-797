# Erdős Problem 797: Grünbaum's conjecture a(r) = r+1 fails for every r ≥ 7

An acyclic colouring is a proper vertex colouring without two-coloured cycles; a(r) is the largest number of colours needed by a graph of maximum degree r. **The questions of Problem 797 (order of growth, and a(r) = o(r²)) were answered by Alon, McDiarmid and Reed in 1991**: c·r^{4/3}/(log r)^{1/3} ≤ a(r) ≤ 50·r^{4/3}. This repository is about small r. Grünbaum (1973) conjectured a(r) = r+1 for every r. This is a theorem for r ≤ 4 and was known to be false for large r (Erdős; Alon, McDiarmid and Reed); we found no source that names a value of r for which it fails.

Results here (PROOF.md, not peer reviewed):

* **Theorem (by hand).** Let G(n,k) be the complement of the k-th power of the cycle C_n. If n ≥ 5k+2, then a(G(n,k)) = n−k−1; if n = 5k+1, it is n−k−2.
* **Corollary (by hand).** a(r) ≥ r + ⌊(r−1)/3⌋ for every r ≥ 4. So the conjecture is false for every r ≥ 7. The first example is the complement of the square of C_12: 12 vertices, 7-regular, a = 9. With a published upper bound, 9 ≤ a(7) ≤ 12.
* **By computation.** No graph on at most 11 vertices has a(G) > Δ(G)+1. No regular graph on at most 14 vertices is a counterexample for r = 5 or r = 6. These two cases remain open.

Files: `PROOF.md`; `verify.py` (a(G(n,k)) from the definition); `small.py` with `data/` (all 5-regular graphs on 8, 10 and 12 vertices, all 6-regular graphs on 7 to 12 vertices, all 7-regular graphs on 12 vertices; lists from nauty); `regular.cpp` (second program); `smallest.cpp`, `smallest.sh` (all graphs on at most 11 vertices) and `regular.sh` (13 and 14 vertices), both optional, they need nauty; `run_all.sh`; `logs/`; `NOTES.md`.

Run: `sh run_all.sh` (a few seconds, Python 3.8 or later, standard library only; g++ is used if present). It exits with a non-zero status on any failure. It does not run the two optional scripts.

**Use of AI.** Claude Opus 5.6 in Claude Code wrote the proof, the code and the text at the request of Daniel Seijo. No human mathematician has checked them.
