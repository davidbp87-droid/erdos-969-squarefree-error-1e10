Erdős #969 — partial result (finite extrema table; problem remains
open, no prize claimed).

Exact exhaustive scan of E(x)=Q(x)−(6/π²)x over real x≤10^10:
Q(10^10)=6079270942; sup E(x)/x^{1/4}=1.116522528407… at x=43;
inf E(x)/x^{1/4}=−0.966706066714… as x→3620494685⁻; max E=224.7336… at
x=4804033147; min E=−237.1300… pre-jump at 3620494685; decade extrema
table k=1..10 in results.json. Prior/novelty, declared honestly
(searches 25 Dec 2026, dated-search caveat): this problem is NOT
untouched — erdosproblemaday has a PARTIAL working report (29 Jul 2026,
integer extrema to 10^7), and Mossinghoff–Oliveira e Silva–Trudgian
(2021) computed extrema to 10^18, so no record is claimed; the
contribution is a reproducible decade table to 10^10 with real-x
pre-jump infima, not located in sources searched. No erdosproblemaday
submission and no December-2026 Zenodo/DataCite record for #969 were
located; OEIS A013928 b-file/Links could not be retrieved, related
A158819 b-file to 100000. Method: segmented p²-marking sieve, extrema
candidates at integers/pre-jump limits by monotonicity on [n,n+1),
nice -n 10. Verification: Möbius summatory reproduces Q(10^k) k≤10,
independent Python sieve extrema to 10^7, negative controls
(skip p=2, tamper), clean-copy run.sh PASS.

Repository: https://github.com/davidbp87-droid/erdos-969-squarefree-error-1e10

Signed: David Balsa <davidbp87@gmail.com>. Publish consent: yes.
AI disclosure: produced by Muse (Meta), model Muse Spark 1.3, including
adversarial checking; David authorised the work/publication and did not
personally check the mathematics. Not peer reviewed.
