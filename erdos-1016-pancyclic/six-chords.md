# Six chords at orders 63 and 64

The follow-up finds the exact maximum and extends the exact interval through order $67$. [Six-chord maximum](six-chord-maximum.md)

For each $36\le n\le64$, take the Hamiltonian cycle $0,1,\ldots,n-1,0$ and add the six chords

$$
\{1,10\},\quad \{6,n-21\},\quad \{7,9\},\quad
\{7,n-10\},\quad \{8,12\},\quad \{8,14\}.
$$

The resulting graph has a simple cycle of every length from $3$ to $n$. Together with the five-chord exclusion above order $40$, this gives $h(n)=6$ for $41\le n\le64$. Here $h(n)$ is the minimum number of edges in excess of a Hamiltonian cycle. [Erdős problem 1016](https://www.erdosproblems.com/1016) · [Five-chord exclusion](README.md)

The graph at order $n$ is obtained from the graph at order $36$ by replacing the Hamiltonian edge $\{14,15\}$ with a path of length $n-35$, then numbering the enlarged Hamiltonian cycle in order. A simple cycle avoiding the edge keeps its length. A simple cycle using the edge increases its length by $n-36$, so its deficiency from the full order stays the same. Every cycle of the enlarged graph arises in this way because the new interior path vertices have degree two.

The verifier enumerates cycles in the single graph at order $36$, takes the smallest vertex as the starting point and counts each orientation pair once. The resulting sets are

| Cycles in the base graph | Values |
| --- | --- |
| Lengths avoiding $\{14,15\}$ | $3,4,\ldots,32$ |
| Deficiencies from $36$ using $\{14,15\}$ | $0,1,\ldots,31$ |

The enlarged graph therefore covers the intervals $[3,32]$ and $[n-31,n]$, which together fill $[3,n]$ when $n\le64$. The same construction at order $65$ misses length $33$. The book by George, Khodkar and Wallis discusses a separate construction at order $65$ in its analysis of Sridharan's graphs. [*Minimal Pancyclicity*, pp. 43–45](https://doi.org/10.1007/978-3-319-31951-3_4)

Run `python3 erdos-1016-pancyclic/verify_six_chords.py` from the repository root. The script also checks the graphs at orders $63$ and $64$ directly.

This calculation and proof note were developed with OpenAI Codex.
