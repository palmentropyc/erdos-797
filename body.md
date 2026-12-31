**Who answered the problem, and what is added.** The two questions of Problem 797 (estimate f(d), and is f(d) = o(d²)?) were answered by Alon, McDiarmid and Reed (1991): c·d^{4/3}/(log d)^{1/3} ≤ f(d) ≤ 50·d^{4/3}. This note is about small d. Grünbaum conjectured in 1973 that f(d) = d+1 for every d. That was known to be true for d ≤ 4 and false for large d (Erdős). We show by hand, with explicit graphs, that it is false for every d ≥ 7. Only d = 5 and d = 6 remain.

**Statement.** f(d) is the largest acyclic chromatic number a(G) of a graph G of maximum degree d (proper colouring, no two-coloured cycle). Let G(n,k) be the complement of the k-th power of the cycle C_n: vertices Z_n, adjacent if their cyclic distance is larger than k. It is (n−1−2k)-regular.

*Theorem.* Let k ≥ 1. If n ≥ 5k+2, then a(G(n,k)) = n−k−1. If n = 5k+1, then a(G(n,k)) = n−k−2, so the condition n ≥ 5k+2 is sharp.

*Corollary.* f(d) ≥ d + ⌊(d−1)/3⌋ for every d ≥ 4. So f(d) ≥ d+2 for every d ≥ 7.

(Take k = ⌊(d−1)/3⌋ and n = d+1+2k.) The first example with a > d+1 is the complement of the square of the 12-cycle: 12 vertices, 7-regular, a = 9. PROOF.md has a short separate proof for it. By computation, no graph on at most 11 vertices has a(G) > Δ(G)+1, so this example has the least possible number of vertices.

**Known.**
- Grünbaum (Israel J. Math. 14, 1973) proved the conjecture for d ≤ 3, Burstein (1979) and Kostochka for d = 4. We quote this from Kostochka and Stocker (2011).
- Erdős (reported by Albertson and Berman, 1976) proved f(d) = Ω(d^{4/3−ε}). This bound and the one of 1991 are of larger order than ours for large d. The proof of 1991 is probabilistic, and its authors write that they have no explicit construction of graphs with a(G) ≫ Δ(G); our graphs are explicit but reach only about 4d/3. We found no source that names a value of d for which the conjecture fails.
- Kostochka and Stocker (Ars Math. Contemp. 4, 2011) proved f(5) ≤ 7 and wrote: "We do not know whether a(5) is 7 or 6, and do not have a strong opinion about it." Their full text contains no explicit counterexample and names no d for which the conjecture fails.
- A paper of 2021 on maximum degree 7 (Graphs and Combinatorics, doi 10.1007/s00373-020-02254-w) proves f(7) ≤ 12, so now 9 ≤ f(7) ≤ 12. Its zbMATH review says of the conjecture: "Up to now, this conjecture has been proven for Δ ≤ 4." We could not open the paper itself.

**Method.** Colour classes of G(n,k) are cliques of the power of the cycle, that is, sets inside k+1 consecutive vertices. A colouring with classes Q uses n − Σ(|Q|−1) colours, so one has to show Σ(|Q|−1) ≤ k+1 over the classes with at least two vertices.
1. Lift two classes to the integers so that some element of one is within k of some element of the other. If (second largest element of one) − (second smallest element of the other) > k, there is a two-coloured 4-cycle.
2. If all classes can be lifted consistently, let a be the least second smallest element and b the greatest second largest element. Then b − a ≤ k, and counting elements in [a,b] gives Σ(|Q|−1) ≤ k+1.
3. Otherwise the classes go round the cycle. Then all of them are pairs, they split into three groups, and adding six inequalities round the cycle gives (number of classes) ≤ 6k+3−n.

The pairs {−k,0} and {i,i+k}, 1 ≤ i ≤ k, show that k+1 is attained.

**How to check.** The proof (PROOF.md, Sections 2–5) does not use a computer. `sh run_all.sh` (Python standard library, a few seconds) computes a(G(n,k)) from the definition for k = 1 (n ≤ 14), k = 2 (n ≤ 18), k = 3 (n = 17, 18), k = 4 (n = 22) and for n = 5k+1, k ≤ 4.

**By computation only** (nauty, own programs, logs included).
- No graph on at most 11 vertices has a(G) > Δ(G)+1.
- The example above is the only one among the 1547 7-regular graphs on 12 vertices.
- No regular graph on at most 14 vertices needs more than d+1 colours for d = 5 or d = 6 (3459386 and 21609301 graphs on 14 vertices). This does not decide f(5) or f(6).

**What is not ours.** The conjecture, the cases d ≤ 4, the failure for large d, and all upper bounds.

**Status.** Not peer reviewed. Claude Opus 5.6 in Claude Code wrote the proof, the code and the text at the request of Daniel Seijo. No human mathematician has checked it.
