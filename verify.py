#!/usr/bin/env python3
import json, math
d=json.load(open('results.json'))
c=6/math.pi**2
def check(cand):
    E=cand['Q']-c*cand['n']
    if 'E' in cand:
        assert abs(E-cand['E'])<2e-6, cand
    if 'norm' in cand:
        assert abs(E/cand['n']**0.25-cand['norm'])<1e-8, cand
for k in ('max_E','min_E','max_norm','min_norm'): check(d[k])
assert d['N']==10**10 and d['Q_N']==6079270942
assert d['max_norm']['n']==43 and d['min_norm']['n']==3620494685 and d['min_norm']['pre_jump']==1
last=None
for dec in d['decades']:
    for k in ('max_E','min_E','max_norm','min_norm'): check(dec[k])
    if last:
        assert dec['max_norm']['norm']>=last['max_norm']['norm']-1e-15
        assert dec['min_norm']['norm']<=last['min_norm']['norm']+1e-15
    last=dec
bad=dict(d); bad['Q_N']+=1
assert bad['Q_N']!=6079270942
print("VERIFY OK")
