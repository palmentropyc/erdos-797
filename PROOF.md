# Grünbaum's conjecture a(r) = r+1 fails for every r ≥ 7

The questions of Erdős Problem 797 (the order of a(r), and whether a(r) = o(r²)) were answered by Alon, McDiarmid and Reed in 1991. This note adds explicit graphs showing that a(r) = r+1 fails for every r ≥ 7.

An *acyclic colouring* of a graph is a proper vertex colouring in which no cycle uses only two colours. a(G) is the smallest number of colours, and a(r) is the maximum of a(G) over all graphs G of maximum degree at most r (this is f(r) in Erdős Problem 797).

## 0. What was known

* Grünbaum (Israel J. Math. 14 (1973), 390–408) conjectured a(r) = r+1 for every r and proved it for r ≤ 3. Burstein (1979) and Kostochka proved it for r = 4. (We quote the conjecture from Kostochka and Stocker; we have not seen the paper of 1973.)
* The conjecture is false for large r: Erdős (reported by Albertson and Berman, 1976) proved a(r) = Ω(r^{4/3−ε}); Alon, McDiarmid and Reed (Random Structures Algorithms 2 (1991), 277–288) proved c·r^{4/3}/(log r)^{1/3} ≤ a(r) ≤ 50·r^{4/3} for r ≥ 2. Their lower bound comes from random graphs, and their concluding remark 5 says: "We do not have any explicit construction of graphs G for which A(G) ≫ Δ(G)". We found no source that names a value of r for which the conjecture fails; by a rough estimate of ours, the random graph argument, made explicit as it stands, gives only values of r above about a thousand.
* Kostochka and Stocker (Ars Math. Contemp. 4 (2011), 153–164) proved a(5) ≤ 7 and a(r) ≤ 1+⌊(r+1)²/4⌋, and wrote: "We do not know whether a(5) is 7 or 6, and do not have a strong opinion about it." On the conjecture they say that "for large r, Grünbaum's conjecture is incorrect in a strong sense" and cite the asymptotic lower bounds above. We searched the full text (author's copy, https://kostochk.web.illinois.edu/docs/2012/amc11s.pdf): it contains no explicit counterexample and names no value of r for which the conjecture fails.
* A paper of 2021 (J. Wang, L.-Y. Miao, W.-Y. Song, Y.-L. Liu, Acyclic coloring of graphs with maximum degree 7, Graphs and Combinatorics 37 (2021), 455–469, doi:10.1007/s00373-020-02254-w) proves a(7) ≤ 12; its zbMATH review quotes the conjecture a(G) ≤ Δ+1 and says "Up to now, this conjecture has been proven for Δ ≤ 4". (We read the review, not the paper, for which we found no open copy. So we cannot say whether the paper itself mentions an example for a small r.)

## 1. Result

For k ≥ 1 and n > 2k+1 let C_n^k be the graph on Z_n in which two vertices are adjacent if their cyclic distance is at most k. Let G(n,k) be its complement; it is (n−1−2k)-regular.

**Theorem 1.** Let k ≥ 1. If n ≥ 5k+2, then a(G(n,k)) = n−k−1. If n = 5k+1, then a(G(n,k)) = n−k−2.

So the condition n ≥ 5k+2 in the first statement is sharp for every k.

**Corollary 2.** For every r ≥ 4, a(r) ≥ r + ⌊(r−1)/3⌋. In particular a(r) ≥ r+2 for every r ≥ 7, so Grünbaum's conjecture is false for every r ≥ 7.

*Proof of the corollary.* Put k = ⌊(r−1)/3⌋ ≥ 1 and n = r+1+2k. Then r ≥ 3k+1, so n ≥ 5k+2, and G(n,k) is r-regular with a(G(n,k)) = n−k−1 = r+k. For r ≥ 7 we have k ≥ 2. ∎

The smallest graph of the family with a(G) > Δ(G)+1 is the complement of the square of the 12-cycle: 12 vertices, 7-regular, a = 9. With the upper bound quoted above, 9 ≤ a(7) ≤ 12. Section 5 has a short separate proof for this graph. By computation (Section 6) no graph on at most 11 vertices has a(G) > Δ(G)+1. For r = 5 and r = 6 the corollary only gives the trivial bound r+1, and we do not decide these two cases.

For large r the bound of Alon, McDiarmid and Reed is of larger order than Corollary 2. The point of Corollary 2 is that it holds for every r ≥ 4, with explicit graphs. These graphs only have a(G) of about 4Δ(G)/3, so they do not answer remark 5 quoted above.

*Remark (cubic graphs).* If one only wants some explicit r with a(r) > r+1, there is an easy example that we did not find in print. Let H be a cubic graph of girth at least 7 on n vertices and G its complement, which is (n−4)-regular. The colour classes of G with at least two vertices are edges of H, and between any two of them there is an edge of H (otherwise there is a two-coloured 4-cycle). Three such classes would give six edges of H on six vertices, hence a cycle of length at most 6. So there are at most two such classes, and two are possible (the first and the last edge of a path with three edges). Hence a(G) = n−2 = (n−4)+2. The smallest such H is the McGee graph with n = 24, so r = 20.

## 2. Reformulation

Let H = C_n^k and G = G(n,k), n ≥ 5k+1. The colour classes of a proper colouring of G are cliques of H. If Q_1, …, Q_m are the classes with at least two vertices, the number of colours is n − Σ(|Q_i|−1). The colouring is acyclic if and only if for all i ≠ j the G-edges between Q_i and Q_j form a forest (a class with one vertex cannot take part in a two-coloured cycle, since such a cycle has at least two vertices of each colour).

Call a family of pairwise disjoint cliques of H, each with at least two vertices, *good* if between any two members the edges of G form a forest. The *weight* of a family is Σ(|Q|−1). Theorem 1 says that the maximum weight of a good family is k+1 if n ≥ 5k+2 and k+2 if n = 5k+1.

**Lower bound for the weight.** Take {−k, 0} and {i, i+k} for 1 ≤ i ≤ k (modulo n). These are k+1 pairs of adjacent vertices of H; the 2k+2 vertices lie in [−k, 2k] and are distinct modulo n. The members contain 0, 1, …, k respectively, so between any two of them there is an edge of H, hence at most three edges of G, and these form a forest. The family is good and has weight k+1. So a(G(n,k)) ≤ n−k−1.

For n = 5k+1 take {i, i+k} for 0 ≤ i ≤ k−1, {2k, 3k} and {4k, 5k}. These are k+2 disjoint pairs of adjacent vertices of H. Any two are joined by an edge of H: the starting points of the first k pairs differ by at most k−1; 2k−(i+k) = k−i ≤ k; 4k−3k = k; and 5k is at cyclic distance i+1 ≤ k from i. So the family is good, has weight k+2, and a(G(5k+1,k)) ≤ n−k−2.

The rest of the proof shows that no good family has weight larger than k+1 if n ≥ 5k+2, or larger than k+2 if n = 5k+1.

## 3. Cliques, lifts, and two lemmas

**Cliques.** Every clique Q of H with |Q| ≥ 2 lies in a set of k+1 cyclically consecutive vertices. Indeed, let d ≤ k be the largest cyclic distance in Q, attained by the vertices 0 and d (after a translation). Another vertex z of Q can be written with |z| ≤ d. If z < 0, then d−z ≤ 2k and n−(d−z) ≥ 3k+1, and the cyclic distance d of z and d, which is at most d, must be d−z > d, a contradiction. So 0 ≤ z ≤ d.

A *lift* of Q is a set of integers in an interval of length at most k that is mapped bijectively onto Q modulo n. Two lifts of Q differ by a multiple of n. For a finite set of integers q_1 < … < q_s with s ≥ 2 put

 α = q_2 (the second smallest element), β = q_{s−1} (the second largest element), w = α − β.

So w = q_2 − q_1 ∈ [1,k] if s = 2, and w ≤ 0 if s ≥ 3.

Two lifts, of different members Q, Q′ of a good family, are *close* if some element of the first and some element of the second differ by at most k.

**Lemma 3.** Let Q ≠ Q′ be members of a good family and let P be a lift of Q. There is exactly one lift P′ of Q′ that is close to P, and it satisfies β(P′) − α(P) ≤ k and β(P) − α(P′) ≤ k.

*Proof.* If no vertex of Q were adjacent in H to a vertex of Q′, then G would contain all edges between Q and Q′, hence a 4-cycle. So a close lift exists. Let P ⊂ [c, c+k]. A lift close to P has an element in [c−k, c+2k] and therefore lies in [c−2k, c+3k]. Two different lifts of Q′ differ by at least n ≥ 5k+1, so they cannot both lie in this interval of length 5k. Hence P′ is unique, and for p ∈ P, p′ ∈ P′ the corresponding vertices are adjacent in H if and only if |p−p′| ≤ k (if they are adjacent, some lift of Q′ has an element within k of p; that lift is close to P, so it is P′, and its element is p′).

Suppose β(P′) − α(P) > k. The two smallest elements of P are at most α(P), the two largest elements of P′ are at least β(P′). So each of the first two differs by more than k from each of the last two. The four corresponding vertices form a 4-cycle in G between Q and Q′, a contradiction. The other inequality follows by symmetry (P is the lift of Q close to P′). ∎

**Lemma 4.** Let 𝓕 be a non-empty finite family of pairwise disjoint sets of integers, each with at least two elements and contained in an interval of length k, such that β(P′) − α(P) ≤ k for all P ≠ P′ in 𝓕. Then Σ_{P∈𝓕} (|P|−1) ≤ k+1.

*Proof.* Let a = min α(P) and b = max β(P). Then b − a ≤ k: if a and b come from different members this is the hypothesis, and if they come from the same member it holds because the member lies in an interval of length k.

*Case b ≥ a.* Let P = {q_1 < … < q_s} ∈ 𝓕. The elements q_2, …, q_{s−1} lie in [a,b], because q_2 ≥ a and q_{s−1} ≤ b. Also q_1 ≤ q_{s−1} ≤ b and q_s ≥ q_2 ≥ a. So q_1 ∈ [a,b] unless q_1 < a, and q_s ∈ [a,b] unless q_s > b. Hence P has at least s−1 elements in [a,b], unless q_1 < a and q_s > b; call P *crossing* in that case; then it has s−2 elements in [a,b]. Let c be the number of crossing members. Since the sets are disjoint, Σ(|P|−1) ≤ (b−a+1) + c. If c = 0 this is at most k+1. If c ≥ 1, the largest elements of the crossing members are c different integers greater than b, so one of them is at least b+c; the smallest element of the same member is at most a−1. So k ≥ (b+c)−(a−1) = b−a+1+c, and the sum is at most k.

*Case b < a.* Every member has q_2 ≥ a > b ≥ q_{s−1}, so s = 2, q_1 ≤ b ≤ a−1 and q_2 ≥ a. The |𝓕| numbers q_2 are different, so one of them is at least a+|𝓕|−1, and k ≥ q_2−q_1 ≥ |𝓕| for that member. So the sum, which is |𝓕|, is at most k. ∎

## 4. Proof of Theorem 1

Let 𝓕 be a good family with at least one member. Choose a member X and a lift X̂ of it. For every other member Q let Q̂ be the lift of Q close to X̂ (Lemma 3). For Q ≠ Q′ in 𝓕 let m(Q,Q′) be the integer such that Q̂′ + m(Q,Q′)·n is the lift of Q′ close to Q̂. Then m(Q′,Q) = −m(Q,Q′), and m(X,Q) = 0 for every Q.

For three different members put h(P,Q,R) = m(P,Q) + m(Q,R) + m(R,P). Then h changes its sign when two arguments are exchanged, and is invariant under cyclic shifts. For four different members

 h(P,Q,R) = h(P,Q,S) + h(Q,R,S) + h(R,P,S),  (1)

because the terms with S cancel in pairs.

**Lemma 5.** h takes only the values −1, 0, 1. If h(P,Q,R) = 1, then |P| = |Q| = |R| = 2.

*Proof.* Start with the lift P₀ = P̂ of P, let Q₀ be the lift of Q close to P₀, R₀ the lift of R close to Q₀, and P₁ the lift of P close to R₀. Then P₁ = P₀ + h(P,Q,R)·n. For consecutive lifts A, B in this chain Lemma 3 gives

 α(B) − α(A) = (β(B) − α(A)) + w(B) ≤ k + w(B).  (2)

Adding the three inequalities, h(P,Q,R)·n ≤ 3k + w(P) + w(Q) + w(R) ≤ 6k < 2n, so h ≤ 1; exchanging two arguments gives h ≥ −1. If h = 1, then w(P)+w(Q)+w(R) ≥ n−3k ≥ 2k+1. Each of the three numbers is at most k, so each is at least 1. So each is positive, so the three sets have two elements. ∎

**Case 1: h(X,Q,Q′) = 0 for all Q, Q′.** Then m(Q,Q′) = 0 for all Q, Q′, so the lifts Q̂ are pairwise close. They are disjoint, since the members are disjoint. By Lemma 3 they satisfy the hypothesis of Lemma 4, and the weight of 𝓕 is at most k+1. (This includes families with one or two members.)

**Case 2: h(X,Q,Q′) ≠ 0 for some Q, Q′.** Note that h(X,Q,Q′) = m(Q,Q′), so m only takes the values −1, 0, 1. Let

 B = {Q : m(Q,Q′) = 1 for some Q′}, C = {Q′ : m(Q,Q′) = 1 for some Q}, A = 𝓕 ∖ (B ∪ C).

By assumption B and C are non-empty. Since m(X,Q) = 0 for all Q, X ∈ A.

(i) *Positions.* Let m(Q,Q′) = 1. The chain X̂, Q̂, Q̂′+n, X̂+n consists of close lifts, so (2) gives

 α(Q̂) − α(X̂) ≤ 2k, α(Q̂′)+n − α(Q̂) ≤ 2k, α(X̂) − α(Q̂′) ≤ 2k.

The three left sides add up to n ≥ 5k+1, so each of them is at least n−4k ≥ k+1. Hence

 α(Q̂) ≥ α(X̂)+k+1 for Q ∈ B, α(Q̂′) ≤ α(X̂)−k−1 for Q′ ∈ C.  (3)

In particular B ∩ C = ∅.

(ii) *m(Q,Q′) = 1 for all Q ∈ B, Q′ ∈ C.* If m(Q,Q′) = −1, then m(Q′,Q) = 1 and Q′ ∈ B, contrary to B ∩ C = ∅. If m(Q,Q′) = 0, then Q̂′ and Q̂ are close, and (2) gives α(Q̂)−α(Q̂′) ≤ 2k, contrary to (3), by which this difference is at least 2k+2.

(iii) *m(Q,Q′) = 0 if Q ∈ A and Q′ ∈ 𝓕.* Otherwise Q ∈ B or Q ∈ C.

(iv) *Every member of 𝓕 has two elements.* Take Y ∈ B, Z ∈ C with m(Y,Z) = 1. For members of B and C, and for X, this follows from Lemma 5 applied to a triple X, Q, Q′ with m(Q,Q′) = 1. For Q ∈ A, Q ≠ X, use (1) with S = Q: 1 = h(X,Y,Z) = h(X,Y,Q) + h(Y,Z,Q) + h(Z,X,Q), where h(X,Y,Q) = m(Y,Q) = 0 and h(Z,X,Q) = m(Q,Z) = 0 by (iii). So h(Y,Z,Q) = 1 and Lemma 5 gives |Q| = 2.

(v) *Counting.* So every lift is a pair {x < y} with y − x ≤ k, α = y, β = x. For D ∈ {A,B,C} let x_D be the largest x and y_D the smallest y among the lifts Q̂, Q ∈ D. The |D| numbers x are different, so some member has x ≤ x_D − (|D|−1); its y is at least y_D, and therefore

 y_D − x_D ≤ k − |D| + 1.  (4)

By (iii), members of A and B, and members of C and A, have close lifts Q̂; by (ii), Q̂ and Q̂′+n are close for Q ∈ B, Q′ ∈ C. Lemma 3, applied to the members at which the extreme values are attained, gives

 x_B − y_A ≤ k, x_C + n − y_B ≤ k, x_A − y_C ≤ k.  (5)

The sum of the left sides of (4) for D = A, B, C and of (5) is n. Therefore n ≤ 3k + 3(k+1) − |𝓕|, that is, |𝓕| ≤ 6k+3−n. This is at most k+1 if n ≥ 5k+2 and equal to k+2 if n = 5k+1. By (iv) the weight of 𝓕 is |𝓕|. Together with Case 1 this proves Theorem 1. ∎

## 5. A separate proof for 12 vertices

Let H be the square of C_12 (vertices Z_12, distance 1 or 2) and G its complement. We show directly that no good family of H has weight 4 or more; so a(G) ≥ 12−3 = 9.

The cliques with three vertices are {i,i+1,i+2}, and there are none with four. So a good family of weight at least 4 contains two triples, or a triple and two pairs, or four pairs. Two members of a good family are joined by an edge of H (otherwise there is a two-coloured 4-cycle); call them joined.

*A triple T = {0,1,2} and a pair Q.* If two vertices of T had no H-neighbour in Q, these two and Q would form a two-coloured 4-cycle. So at least two vertices of T have an H-neighbour in Q. The H-neighbours outside T are 10, 11 for the vertex 0; 11, 3 for 1; 3, 4 for 2. If Q contained neither 3 nor 11, then 1 would have no neighbour in Q, so Q would contain 10 and 4, which are not adjacent in H. So Q contains 3 or 11, and Q is one of {3,4}, {3,5}, {10,11}, {9,11}. Two disjoint pairs of this list are not joined (the distance between {3,4,5} and {9,10,11} is 4). So T and two pairs are impossible. If T and a second triple T′ were in a good family, all three pairs contained in T′ would be in the list; but each pair of the list contains 3 or 11, and T′ cannot contain both, so the pair obtained from T′ by leaving out this vertex is not in the list.

*Four pairs* {x_i, x_i+s_i}, s_i ∈ {1,2}. If two pairs are joined, the cyclic distance of their starting points is at most 2+2 = 4, and if x_j = x_i+t with 1 ≤ t ≤ 4, then t ≤ s_i+2. The four starting points are different and divide the cycle into four gaps with sum 12. Every gap, and every sum of two consecutive gaps, is at most 4 or at least 8. If all gaps are at most 4, then of the two complementary sums g₁+g₂ and g₃+g₄ one is at least 8, say g₁ = g₂ = 4 and g₃+g₄ = 4; then g₂+g₃ is 5, 6 or 7, a contradiction. So one gap is at least 8, and we can write the starting points as x₁ < x₂ < x₃ < x₄ ≤ x₁+4, where x₄ ≤ x₁+s₁+2. If s₁ = 1, they are x₁, x₁+1, x₁+2, x₁+3, and x₁+1 lies in the first two pairs, a contradiction. If s₁ = 2, then x₁+2 lies in the first pair, so the starting points are x₁, x₁+1, x₁+3, x₁+4. The second pair ends at x₁+2, which lies in the first pair, or at x₁+3, which lies in the third, a contradiction. ∎

## 6. Results by computation only

* **No graph on at most 11 vertices has a(G) > Δ(G)+1.** So the complement of C_12² is a counterexample with the least number of vertices, among all graphs, regular or not. The program `smallest.cpp` runs through the complements H, generated with geng (nauty). With d = n−1−Δ(G), the minimum degree of H, one needs a good family of weight at least d. Deleting an edge of H between two vertices of degree larger than d keeps d and adds an edge to G, so a(G) does not decrease; so only the graphs H are tested in which the vertices of degree larger than d are independent. (30410 reduced graphs H on 2 to 11 vertices, 27775 of them on 11; `smallest.sh`, output in `logs/smallest.txt`.)
* **Uniqueness.** Among the 1547 7-regular graphs on 12 vertices, the complement of C_12² is the only one without an acyclic 8-colouring. Irregular graphs on 12 vertices were not tested.
* **The cases r = 5 and r = 6** remain open: 6 ≤ a(5) ≤ 7 and 7 ≤ a(6) ≤ 11 (the last bound is due to Hocquard, 2011). No regular graph on at most 14 vertices is a counterexample: every 5-regular graph on at most 14 vertices has an acyclic 6-colouring (1, 3, 60, 7849, 3459386 graphs on 6, 8, 10, 12, 14 vertices), and every 6-regular graph on at most 14 vertices has an acyclic 7-colouring (1, 1, 4, 21, 266, 7849, 367860, 21609301 graphs on 7, 8, …, 14 vertices). This says nothing about larger graphs or about irregular graphs on 12 or more vertices.

The graphs were generated with geng. The numbers of graphs agree with the numbers of connected regular graphs in the OEIS (A006821, A006822, A014377) after adding the disconnected ones: 2K_6 on 12 vertices, three graphs K_6 ∪ F on 14 vertices (F 5-regular on 8 vertices), and 2K_7 on 14 vertices. Every colouring found was tested from the definition. Up to 12 vertices the regular cases are repeated by `small.py` from the lists in `data/`. The other cases need nauty (`regular.sh`, `smallest.sh`); their outputs are in `logs/`.

## 7. Checks of Theorem 1

`verify.py` computes a(G(n,k)) from the definition, without using anything from this file, for k = 1 (7 ≤ n ≤ 14), k = 2 (12 ≤ n ≤ 18), k = 3 (n = 17, 18), k = 4 (n = 22) and for n = 5k+1 with k = 1, 2, 3, 4, and finds the values of Theorem 1. It also finds that the complement of the McGee graph needs 22 colours.
