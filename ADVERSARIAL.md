# Adversarial checks — #969
- Second implementations: Möbius summatory for all Q(10^k) to 10^10;
  independent Python sieve extrema to 10^7. Both match results.json.
- Negative controls: skip-p=2 sieve changes Q(10^5); tampered Q_N
  rejected. verify.py recomputes E and normalised values from (n,Q).
- Real-x vs integer trap: infima are pre-jump limits x→n⁻, explicitly
  tracked; monotonicity on [n,n+1) proved in README.
- Floating-point trap: double screening margins 10^-3 (E) / 10^-7
  (normalised) vs double error ~10^-6 in E at 10^10 (~3·10^-9
  normalised); candidates inside margin re-evaluated in long double.
  Extremiser (n,Q) pairs are exact integers.
- Novelty honesty: PARTIAL working report exists (extrema to 10^7);
  Mossinghoff et al. computed to 10^18. No record claimed; only a
  reproducible decade table to 10^10. OEIS A013928 b-file not
  retrievable 25 Dec 2026; declared.
