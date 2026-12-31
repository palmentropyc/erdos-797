# Notes

Searches for earlier work, 28 December 2026:

* Erdős Problem a Day: no submission for 797 in the public list; the address of a working report for 797 answers 404 (there is none). So there is no earlier submission to compare with.
* plasma-ai/erdos (page E0797 and the 1991 claim page), plby/lean-proofs (Erdos797: the 1991 theorem), rjwalters/lean-genius (Erdos797Problem), grandchallenge/MATH-PROGRAMME (0797), 1337isnot1337/solved-conjectures, lefttosolve2/open-math-agents, tokengr1nder, dotcsv/ErdosProblems, AccelerateHumanity/open-math-swarm, xiao-qiu-qiu/lean4-open-problems: nothing on a(r) for small r or on Grünbaum's bound r+1.
* GitHub repositories: "Kostochka Stocker", "Grünbaum acyclic coloring", "Burstein acyclic", "Kostochka acyclic", "McDiarmid Reed acyclic", "acyclic chromatic number", "acyclic chromatic degree", "acyclic coloring conjecture", "Hocquard acyclic", "acyclic question": mostly edge colouring. The repositories on vertex colouring that appeared are programs (N-DPH/AcyclicGraphColoringviaSAT, radieus/acyclic-coloring, Alkuerissa/AcyclicGraphColoring) and dylanireland/acyclic-coloring-double-cover (graph against its bipartite double cover; nothing on the maximum degree). GitHub code: "Grünbaum acyclic coloring", "acyclic chromatic number" with "complement": nothing relevant.
* DataCite and Zenodo: "acyclic chromatic number maximum degree", "Grünbaum conjecture acyclic colouring", "acyclic colouring lower bound maximum degree", "acyclic chromatic number power of cycle complement", "Burstein", "Dieng Hocquard Naserasr", "Fiedorowicz": nothing relevant.
* T. Rudd, Working Notes in Mathematics and Statistics (Zenodo 25705351 and 25705507, returned by a DataCite query): searched through its GitHub repository; it contains nothing on acyclic colouring.
* Web search: ten queries on lower bounds for small maximum degree, on counterexamples to a(r) = r+1, on circulant graphs and complements of cycle powers, and on the papers for maximum degree 5, 6 and 7. The explicit examples found there need Δ+1 colours (K_n, and K_{2n} minus a perfect matching). OpenAlex was not available.

Sources read: Alon, McDiarmid and Reed 1991 (full text on N. Alon's page: introduction, statement of the results and concluding remarks); Kostochka and Stocker 2011 (introduction; on 31 December the full text was searched, see the end); Sereni and Volec, arXiv:1312.5600 (introduction); Chuet, Cohen and Pirot, arXiv:2211.08417 (parts); Hocquard's note on maximum degree 6; slides of Dieng, Hocquard and Naserasr; the zbMATH review of the paper on maximum degree 7 (through the MaRDI portal).

Why the result is not a consequence of what was known: the lower bounds of Erdős and of Alon, McDiarmid and Reed are asymptotic, and the papers and reports that we read name no value of r at which a(r) = r+1 fails. The random graph argument of 1991 could be made explicit; by our rough estimate, as written, it then gives only values of r above about a thousand. Adding disjoint components or isolated vertices to one counterexample does not help for larger r either; the corollary needs an example for each r, and the family gives one.

How the example was found: a local search over 4-regular graphs H on 12 vertices for a graph whose complement has no acyclic 8-colouring; the enumeration of all 1547 graphs shows that H is unique, and it is the square of C_12.

## Review before publication (28 December 2026)

A second session of the same model, which did not take part in the work, checked the text as a referee. It rederived the proof line by line, found no gap, and repeated the computations with its own programs (Theorem 1 up to k = 6, all 5-regular graphs on 14 and all 6-regular graphs on 13 vertices, all graphs on at most 11 vertices). This is not a review by a human mathematician. Changes made after the report:

* Theorem 1 now also gives the value for n = 5k+1, which shows that the condition is sharp for every k. The family of pairs for n = 5k+1 and the short proof for the complement of the square of C_12 (PROOF.md, Section 5) are due to the referee session; we checked them line by line.
* The computation for all graphs on at most 11 vertices was proposed by the referee session. `smallest.cpp` was written separately; the numbers of graphs read and tested on 11 vertices agree with those of the referee session for minimum degrees 3, 4 and 5 of the complement.
* The remark on complements of cubic graphs of girth at least 7 was added.
* The case of 6-regular graphs on 14 vertices was completed.
* Step 1 of the method in body.md was false as written (it did not say that the lifts have to be close) and was corrected. The description of `data/` in README.md was corrected.
* The paper of Alon, McDiarmid and Reed was read and its concluding remark 5 is quoted.

Sources that we could not open: Grünbaum 1973; Albertson and Berman 1976 (the report of Erdős's lower bound); Jensen and Toft, Graph Coloring Problems, Section 4.11; Burstein 1979; Kostochka's papers of 1976 and 1978; Toft's list of 75 graph colouring problems; Wang and Miao, Discrete Math. 342 (2019), on maximum degree 6 (a search excerpt says a(G) ≤ 9 for Δ ≤ 6; not verified, so PROOF.md quotes 11); the paper on maximum degree 7 itself. An earlier example for small r in one of them cannot be excluded.

## Change after review (31 December 2026)

A review (submission s90f7a) asked to check the paper on maximum degree 7 and Kostochka–Stocker directly, in case one of them mentions an explicit small counterexample.

* Kostochka and Stocker 2011: author's copy opened (https://kostochk.web.illinois.edu/docs/2012/amc11s.pdf). We read the introduction and searched the whole text for the conjecture, for lower bounds and for examples. The only statements on the failure of the conjecture are in the introduction and are asymptotic (Erdős; Alon, McDiarmid and Reed). There is no explicit counterexample and no value of r.
* The paper of 2021 on maximum degree 7: still not opened. OpenAlex lists no open copy. This point stays open, and a person with library access should look at its introduction.
* Fiedorowicz and Sidorowicz, arXiv:1511.04207 (introduction read): lists the upper bounds for maximum degree 3 to 6; no lower bound and no counterexample.
* OpenAlex was available this time. We read the titles of the works that it lists as citing the paper of 2021 (7 works), and of those with "acyclic" colouring in the title among the works citing Kostochka–Stocker (23) and Alon–McDiarmid–Reed (261). No title announces a counterexample or a lower bound for small r. The papers themselves were not opened.

PROOF.md (Section 0) and body.md were changed accordingly. No result changed.
