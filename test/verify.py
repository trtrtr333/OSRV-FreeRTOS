"""Проверка 17 журналов запуска ядра FreeRTOS, Python 3."""
from pathlib import Path
import re
folder = Path(__file__).resolve().parents[1] / 'results'
def log(n, m=0):
    return (folder/f'{n:02}-{m}.txt').read_text()
def events(n,m,p):
    return [(int(t),int(x)) for t,x in
            re.findall(r'(\d+) +D'+str(p)+r'=(\d)',log(n,m))]
for n, periods in [(1,[62,89]),(2,[16,23,31,39])]:
    for m in [0,1]:
        for i,dt in enumerate(periods):
            rows=events(n,m,8+i)
            assert len(rows)>=3
            for k,(t,x) in enumerate(rows):
                assert x==1-k%2 and abs(t-(k+1)*(dt if m else periods[0]))<=2
for m in range(4):
    assert events(3,m,8)
    assert bool(events(3,m,9)) == (m!=1)
for m in [0,1]:
    assert events(4,m,8) and bool(events(4,m,9))==bool(m)
assert events(5,0,8) and not events(5,0,9)
a,b=events(5,1,8),events(5,1,9)
assert sum(x for t,x in a)==5 and b[0][0]>=a[-1][0] and len(b)>1
values=list(map(int,log(6).split()))
assert len(values)>=8 and values==list(range(1,len(values)+1))
for n,k in [(7,1),(8,3)]:
    assert 'It is ordinary task' in log(n)
    assert re.findall('count=(\\d+)',log(n))==list('1'*k+'2'*k+'3'*k)
assert any('*' in s and '-' in s for s in log(9).splitlines())
lines=log(9,1).split('\n')[:-1] # Последняя строка может быть неполной.
assert len(lines)>=3 and set(lines)=={'*'*21,'- '*20}
print('PASS: 17/17')
