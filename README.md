# Erdős Problem #696 — exact h(n), H(n) census for n ≤ 10^7

Finite partial result only. Problem #696 asks to estimate h(n), the longest
chain of prime divisors p1<...<pl of n with p_{i+1} ≡ 1 (mod p_i), and H(n),
the longest such chain of (integer) divisors of n, and whether H(n)/h(n) → ∞
for almost all n. This is **already solved in substance in 2026** (GPT-5.5
proofs; Lean formalisation, normal orders h(n) ~ (1/2)log_* n,
H(n) ~ log_* n a.a., ratio → 2 a.a.). No new asymptotic, no complete
solution, no prize claim. This package is an exact finite census.

Convention: H(n) as stated allows d1=1, which can always be prepended, so
H(n)=H'(n)+1 for n>1 where H'(n) is the longest chain with all terms >1.
Both are reported; H(1)=1, H'(1)=0, h(1)=0.

## Result (main.c, exact sieve + divisor DP; see results.txt)
For n ≤ 10,000,000:
- max h(n) = 5, first at n=71862; 625 values of n have h(n)=5.
- max H'(n) = 18 (so max H(n)=19), first at n=3603600; 2 values have H'=18.
- max H'(n)/h(n) = 18/3 = 6 at n=3603600.
- sum h(n) = 18,638,557; sum H'(n) = 22,974,593 (means 1.8638557, 2.2974593).
- Full distributions and first occurrences are in results.txt, e.g.
  h counts (0..5): 1, 3249172, 4952663, 1709222, 88317, 625;
  H' counts (0..18): 1, 2785709, 3955938, 1775622, 887971, 335833, 163977,
  52822, 26323, 9076, 2571, 2994, 755, 295, 70, 15, 13, 13, 2.
  (Note the non-monotone H' counts at 10/11: 2571 vs 2994.)

## Novelty check (2026-12-26, before computing)
Catalogue OEIS references for #696 are A399769 and A400930; their OEIS
pages, b-files and Links were **not located** in web search on 2026-12-26,
so no claim is made that these census values are absent from OEIS — this is
declared unchecked. Erdős Problem a Day: no reader submission on #696 was
located; Zenodo/DataCite/web searches located no December-2026 claim for
such a census (the 2026 solution/Lean work above is declared prior work).
This is a dated search, not a priority proof; the problem is not untouched.

## Verification
`./run.sh` recompiles main.c, recomputes the full census under `nice -n 10`
(about a minute under load), recomputes X=20000 into small.txt, and runs
verify.py: an adversarial second implementation (divisors by enumeration,
prime divisors by trial division) matching the X=20000 census exactly, a
maximal-chain witness at n=3603600 checked from the definition, and two
negative controls (mutated count, invalid chain) that must be rejected.

Signed: David Balsa <davidbp87@gmail.com>. Produced with Muse Spark 1.3;
David Balsa did not personally check the computation. No peer review.
