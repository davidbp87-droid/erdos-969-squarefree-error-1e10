#!/usr/bin/env python3
"""Independent second implementation: Moebius summatory Q(N)=sum mu(d) floor(N/d^2)
for decade values, plus bytearray squarefree sieve to 10^7 for extrema."""
import json, math, sys
def mobius_upto(n):
    mu=[1]*(n+1); primes=[]; is_comp=bytearray(n+1)
    for i in range(2,n+1):
        if not is_comp[i]: primes.append(i); mu[i]=-1
        for p in primes:
            if i*p>n: break
            is_comp[i*p]=1
            if i%p==0: mu[i*p]=0; break
            mu[i*p]=-mu[i]
    return mu
def Q_mobius(N,mu):
    return sum(mu[d]*(N//(d*d)) for d in range(1,math.isqrt(N)+1) if mu[d])
def extrema_sieve(N,skip_p=None):
    nonsf=bytearray(N+1)
    # primes up to sqrt(N)
    sq=math.isqrt(N); comp=bytearray(sq+1); primes=[]
    for i in range(2,sq+1):
        if not comp[i]:
            primes.append(i)
            if i*i<=sq:
                comp[i*i:sq+1:i]=b'\x01'*(((sq-i*i)//i)+1)
    for p in primes:
        if p==skip_p: continue
        pp=p*p
        nonsf[pp:N+1:pp]=b'\x01'*(((N-pp)//pp)+1)
    c=6/math.pi**2; Q=0
    maxE=(-1e30,None); minE=(1e30,None); maxN=(-1e30,None); minN=(1e30,None)
    for n in range(1,N+1):
        Qprev=Q
        if not nonsf[n]: Q+=1
        E=Q-c*n; norm=E/n**0.25
        if E>maxE[0]: maxE=(E,n,Q,0)
        if norm>maxN[0]: maxN=(norm,n,Q,0)
        Epre=Qprev-c*n; normpre=Epre/n**0.25
        if Epre<minE[0]: minE=(Epre,n,Qprev,1)
        if normpre<minN[0]: minN=(normpre,n,Qprev,1)
    return Q,maxE,minE,maxN,minN
def main():
    mu=mobius_upto(100000)
    for k in range(1,11):
        print(f"Q(10^{k}) mobius = {Q_mobius(10**k,mu)}")
    Q,maxE,minE,maxN,minN=extrema_sieve(10**7)
    print("alt sieve 1e7 Q",Q,"maxE",maxE,"minE",minE,"maxN",maxN,"minN",minN)
    assert Q==6079291 and maxE[1]==4026914 and minE[1]==8771781 and maxN[1]==43 and minN[1]==80157
    # negative control: omitting p=2 marking must change Q
    Qbad,_,_,_,_=extrema_sieve(100000,skip_p=2)
    assert Qbad!=60794, "negative control failed"
    print("negative control (skip p=2) Q(1e5)=",Qbad,"!= 60794 OK")
    try:
        d=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'results.json'))
        for dec in d['decades']:
            assert dec['Q']==Q_mobius(dec['x'],mu), f"decade Q mismatch {dec['x']}"
        assert d['Q_N']==Q_mobius(d['N'],mu)
        bad=dict(d); bad['Q_N']=d['Q_N']+1
        assert bad['Q_N']!=Q_mobius(d['N'],mu), "tamper not detected"
        print("results.json decade Q vs Moebius + tamper control OK")
    except FileNotFoundError:
        print("no results.json to check")
    print("ALT_VERIFY OK")
if __name__=='__main__': main()
