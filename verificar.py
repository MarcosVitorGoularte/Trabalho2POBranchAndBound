#!/usr/bin/env python3
"""Verificador da bateria do Trabalho 2 (Branch-and-Bound).
Uso:  python3 verificar.py ./bb                 # roda tudo
      python3 verificar.py ./bb --grupo A       # so o grupo A (a01..)
      python3 verificar.py ./bb --caso a01 -v   # um caso, mostrando as saidas
      python3 verificar.py ./bb --timeout 120   # tempo maximo por caso (padrao 60 s)
"""
import sys, os, subprocess, shlex, glob, time

DIR = os.path.dirname(os.path.abspath(__file__))
GRUPOS_NOS_EXATOS = set("abc")          # nos d, divergencia em NOS/INCUMBENTES vira aviso


def parse_entrada(path):
    tok = open(path).read().split(); p = 0
    n = int(tok[p]); m = int(tok[p+1]); sense = tok[p+2]; p += 3
    c = [float(tok[p+j]) for j in range(n)]; p += n
    rows = []
    for _ in range(m):
        a = [float(tok[p+j]) for j in range(n)]; p += n
        rows.append((a, tok[p], float(tok[p+1]))); p += 2
    ints = []
    if p < len(tok) and tok[p] == 'INT':
        if tok[p+1].upper() == 'TODAS': ints = list(range(n))
        else:
            k = int(tok[p+1]); ints = [int(tok[p+2+i]) - 1 for i in range(k)]
    return n, sense, c, rows, ints


def parse_saida(txt):
    d = {}
    for ln in txt.strip().splitlines():
        if ': ' in ln:
            k, v = ln.split(': ', 1); d[k.strip()] = v.strip()
    return d


def close(a, b, tol=1e-4):
    return abs(a - b) <= tol * max(1.0, abs(b))


def checa(nome, got, exp, inst):
    falhas, avisos = [], []
    n, sense, c, rows, ints = inst
    if got.get('STATUS') != exp['STATUS']:
        return ["STATUS: obtido %r, esperado %r" % (got.get('STATUS'), exp['STATUS'])], avisos
    if exp['STATUS'] == 'OTIMA':
        try:
            z = float(got['Z']); x = [float(v) for v in got['X'].split()]
        except Exception:
            return ["linhas Z/X ausentes ou mal formadas"], avisos
        if not close(z, float(exp['Z'])): falhas.append("Z: obtido %s, esperado %s" % (got['Z'], exp['Z']))
        if len(x) != n: falhas.append("X com %d valores (esperado %d)" % (len(x), n))
        else:
            for j in ints:
                if abs(x[j] - round(x[j])) > 1e-6: falhas.append("x%d = %s nao e inteira" % (j+1, got['X'].split()[j])); break
            for i, (a, op, b) in enumerate(rows):
                s = sum(a[j]*x[j] for j in range(n))
                if (op == '<=' and s > b + 1e-5) or (op == '>=' and s < b - 1e-5) or (op == '=' and abs(s-b) > 1e-5):
                    falhas.append("X viola a restricao %d" % (i+1)); break
            if any(v < -1e-6 for v in x): falhas.append("X tem componente negativa")
            if not close(sum(c[j]*x[j] for j in range(n)), z): falhas.append("c.X nao bate com o Z impresso")
            if got['X'].split() != exp['X'].split(): avisos.append("X difere do gabarito (otimo alternativo?)")
    for k in ('NOS', 'INCUMBENTES'):
        if k in exp:
            if got.get(k) != exp[k]:
                msg = "%s: obtido %s, esperado %s" % (k, got.get(k), exp[k])
                (falhas if nome[0] in GRUPOS_NOS_EXATOS else avisos).append(msg)
    return falhas, avisos


def main():
    a = sys.argv[1:]
    if not a or a[0].startswith('-'):
        print(__doc__); sys.exit(2)
    prog = shlex.split(a[0]); grupo = None; caso = None; verb = '-v' in a; tmo = 60
    if '--grupo' in a: grupo = a[a.index('--grupo')+1].lower()
    if '--caso' in a: caso = a[a.index('--caso')+1].lower()
    if '--timeout' in a: tmo = float(a[a.index('--timeout')+1])
    casos = sorted(os.path.basename(f)[:-4] for f in glob.glob(os.path.join(DIR, 'entrada', '*.txt')))
    if grupo: casos = [c for c in casos if c[0] == grupo]
    if caso: casos = [c for c in casos if c == caso]
    placar = {}; avisos_tot = 0; lista_falhas = []
    for nome in casos:
        ent = os.path.join(DIR, 'entrada', nome + '.txt')
        exp = parse_saida(open(os.path.join(DIR, 'esperado', nome + '.out')).read())
        t0 = time.time()
        try:
            r = subprocess.run(prog, stdin=open(ent), capture_output=True, text=True, timeout=tmo)
            got = parse_saida(r.stdout); rc = r.returncode
        except subprocess.TimeoutExpired:
            got = {}; rc = 'timeout'
        dt = time.time() - t0
        if rc == 'timeout': f, av = ["tempo esgotado (%ds)" % tmo], []
        elif rc != 0: f, av = ["codigo de saida %s" % rc], []
        else: f, av = checa(nome, got, exp, parse_entrada(ent))
        ok = not f
        placar.setdefault(nome[0].upper(), [0, 0]); placar[nome[0].upper()][1] += 1
        if ok: placar[nome[0].upper()][0] += 1
        avisos_tot += len(av)
        print("%s  %-4s %6.2fs %s" % ("OK  " if ok else "FALHA", nome, dt, ("  [aviso: " + "; ".join(av) + "]") if av else ""))
        if not ok:
            lista_falhas.append(nome)
            for m in f: print("        -", m)
        if verb:
            print("   --- obtido ---"); print("   " + r.stdout.replace("\n", "\n   ") if rc != "timeout" else "")
    print("\n=== RESUMO ===")
    tot = [0, 0]
    for g in sorted(placar):
        print("grupo %s: %d/%d" % (g, *placar[g])); tot[0] += placar[g][0]; tot[1] += placar[g][1]
    print("TOTAL: %d/%d  (avisos: %d)" % (tot[0], tot[1], avisos_tot))
    if lista_falhas: print("falhas:", " ".join(lista_falhas))
    sys.exit(0 if tot[0] == tot[1] else 1)


if __name__ == '__main__':
    main()
