# Erdős #969 — squarefree counting error extrema, exact to x ≤ 10^10

Finite partial result only. Erdős problem #969 (order of magnitude of
E(x) = Q(x) − (6/π²)x, Q counting squarefree integers ≤ x) remains open;
no prize is claimed and this does not solve it.

## Result (exact exhaustive scan, real x ∈ [0, 10^10])
Q(10^10) = 6,079,270,942.
- sup E(x)/x^{1/4} = 1.116522528407…, attained at x = 43 (Q(43)=29).
- inf E(x)/x^{1/4} = −0.966706066714…, as x → 3620494685⁻
  (pre-jump limit, Q(3620494684)=2,200,996,604).
- max E(x) = 224.733610920841… at x = 4804033147 (Q=2,920,502,173).
- min E(x) = −237.129957054742… as x → 3620494685⁻.
- Decade table (Q(10^k), signed and x^{1/4}-normalised extrema over
  [0,10^k], k=1..10): `results.json`. E.g. Q(10^7)=6,079,291 with
  normalised extrema [−0.868450767030…, 1.116522528407…];
  Q(10^9)=607,927,124.

Real-x extrema are exact candidates, not just integer samples: on each
interval [n, n+1), Q is constant and both E(x) and E(x)/x^{1/4} are
strictly decreasing (derivative numerator −(Q+3cx)/4 < 0), so suprema
occur at integers and infima at pre-jump limits x → n⁻, both of which
the scan evaluates. (n, Q) pairs are exact integers; decimals are
long-double evaluations of those pairs. Double-precision screening in
the C scan uses margins (10^-3 in E, 10^-7 in normalised value) far
above double rounding at this range, and every candidate within the
margin is re-evaluated in long double.

## Method
`solve.c`: segmented sieve marking multiples of p² (p ≤ 10^5) in blocks
of 2^20, cumulative Q, extrema tracking as above. Run with `nice -n 10`
(user time ≈ 2.5 min on the shared machine).

## Novelty / prior-work check (25 Dec 2026, dated-search caveat)
This problem does **not** meet a strict "untouched by anyone" criterion,
declared honestly:
- erdosproblemaday #969 has a PARTIAL working report (29 Jul 2026) with
  exact integer extrema to 10^7 and a correction at the published
  negative extremiser. No erdosproblemaday submission for #969 was
  located in searches on 25 Dec 2026.
- No December-2026 Zenodo/DataCite record for #969 was located in
  searches on 25 Dec 2026 (a Dec-2026 Palomar registration formalises
  the known Evelyn–Linfoot Ω(x^{1/4}) lower bound; not a census).
- Literature computation is far larger: Mossinghoff–Oliveira e
  Silva–Trudgian (2021) determined extrema of E(x)/x^{1/4} to 10^18
  (−1.1254291388… < E(x)/x^{1/4} < 1.11653…), so the x=43 supremum above
  matches the known global value and **no record is claimed**. The
  contribution here is only an exact, reproducible decade-by-decade
  extrema table to 10^10 (extending the working report's 10^7 integer
  extrema, with real-x pre-jump infima), which was not located in the
  sources searched; it may be derivable from prior larger computations.
- OEIS A013928 (number of squarefree integers < n) is the associated
  sequence; its b-file extent/Links could not be retrieved on
  25 Dec 2026. Related A158819 (Q(n) − round(n/ζ(2))) has a b-file to
  n=100000 per its OEIS page. No OEIS record is claimed.

## Verification
- `alt_verify.py`: Möbius summatory Q(N)=Σ μ(d)⌊N/d²⌋ independently
  reproduces Q(10^k) for k=1..10 including Q(10^10)=6079270942;
  independent Python bytearray squarefree sieve reproduces all extrema
  to 10^7 (max E at 4026914, min E pre-jump at 8771781, max norm at 43,
  min norm pre-jump at 80157).
- Negative control: omitting p=2 marking changes Q(10^5) to 81064 ≠
  60794; tampering with Q_N in results.json is detected against Möbius.
- `verify.py`: recomputes E/normalised values from stored (n,Q) pairs,
  checks decade monotonicity and Q(10^k) against Möbius values.
- Clean-copy: `./run.sh` compiles, reruns at 10^7, runs both verifiers.

## Reproduce full run
    gcc -O2 -o solve solve.c -lm
    nice -n 10 ./solve 10000000000 results.json
    python3 alt_verify.py results.json && python3 verify.py
