#!/usr/bin/env python3
"""X5 step 1: mine cross-implementation relations from a cone trace (foc_trace_dump.sh output).

mine_relations.py <trace.csv> <proof> <outdir> [--plant] [--time-cap SECONDS]

Categories (all checked exactly on every row of the regime they are reported for):
  equalities   x == y, x == -y, x == y + c, x == -y + c  (hashing of value vectors, mod 2^64)
  linear       c1*x + c2*y + c3*z + c0 == 0 mod 2^64, |ci| <= 2^16, at most 3 columns (candidates from a nullspace
               mod p = 2^61-1 on a row sample, then verified on all rows over Z_{2^64}, values sign-extended)
  approximate  the same forms with a residual always in [-2, 2] but not always 0 (candidates by float least squares)
  xor          x ^ y ^ z == b over GF(2), Boolean (0/1) columns only
Only relations whose columns include both a hand: and a model: column are listed ("cross"). Column groups that
contain an in: column are copies of a nondet input or cut by construction and count for neither side.

Regimes: a column that a branch does not reach is empty in that row. Mining runs on every distinct row subset
"rows where these columns are present" with >= 200 rows; a relation is reported with the regime it was verified on.
--plant appends synthetic columns with known relations (sanity check of the miner)."""
import argparse
import csv
import itertools
import json
import math
import os
import random
import sys
import time
from collections import defaultdict

import numpy as np

P = (1 << 61) - 1
CMAX = 1 << 16

# model columns whose equality with the hand side the proof asserts (the cone outputs and the coupled state)
ASSERTED = {
    "foc_04_filters": ["model:sspeed.bw_est.Out", "model:sspeed.bstarted.In_old", "model:sspeed.btheta_z.In_old",
                       "model:sspeed.bw_est.in_old", "model:sangle.bw_ref_rl.Out", "model:sangle.btheta_ol.Out",
                       "model:sangle.bw_ref_rl.enable_old", "model:sangle.btheta_ol.enable_old",
                       "model:sangle.btheta_ol.i_old"],
    "foc_10d_step_clarke": ["model:sinp.bia_s.Out", "model:sclarke.bi_beta.Out"],
    "foc_10f_step_park": ["model:spark.bid.Out", "model:spark.biq.Out", "model:bid_f.Out_bits", "model:biq_f.Out_bits"],
    "foc_11a_step_invpark": ["model:smod.bm_alpha.Out", "model:smod.bm_beta.Out"],
    "foc_12c_step_qloop": ["model:scurr.bvq.Out", "model:scurr.bpi_q.i_old", "model:scurr.bpi_q.enable_old"],
    "foc_14_step_vlim": ["model:svlim.bvd_l.Out", "model:svlim.bvq_l.Out"],
}


def side(name):
    return name.split(":", 1)[0]


def s64(v):
    v &= (1 << 64) - 1
    return v - (1 << 64) if v >> 63 else v


def load(path):
    with open(path) as f:
        r = csv.reader(f)
        header = next(r)
        rows = list(r)
    n, k = len(rows), len(header)
    vals = np.zeros((n, k), dtype=np.int64)
    have = np.ones((n, k), dtype=bool)
    for i, row in enumerate(rows):
        for j, v in enumerate(row):
            if v == "":
                have[i, j] = False
            else:
                vals[i, j] = np.int64(s64(int(v)))
    return header, vals, have


def plant(header, vals, have):
    """synthetic columns with known cross relations"""
    full = have.all(axis=0)
    inputs = {vals[:, j].tobytes() for j, h in enumerate(header) if h.startswith("in:")}

    def pick(prefix, avoid_bool=True):
        for j, h in enumerate(header):
            if h.startswith(prefix) and full[j] and np.unique(vals[:200, j]).size > 50 and "wide" not in h \
                    and "sumsq" not in h and "integral" not in h and "i_old" not in h and "phase" not in h \
                    and vals[:, j].tobytes() not in inputs and (-vals[:, j]).tobytes() not in inputs:
                return j
        raise SystemExit("plant: no column " + prefix)

    a, b = pick("model:"), pick("hand:")
    rng = np.random.default_rng(1)
    add = {
        "model:PLANT_lin": vals[:, a] + 2 * vals[:, b],  # model:a + 2*hand:b - PLANT_lin == 0
        "model:PLANT_approx": vals[:, a] - 3 * vals[:, b] + rng.integers(-1, 2, size=vals.shape[0]),
    }
    bools = [j for j, h in enumerate(header) if full[j] and set(np.unique(vals[:, j])) <= {0, 1}
             and np.unique(vals[:, j]).size == 2]
    hb = [j for j in bools if header[j].startswith("hand:")]
    mb = [j for j in bools if header[j].startswith("model:")]
    if hb and mb:
        add["hand:PLANT_xor"] = vals[:, hb[0]] ^ vals[:, mb[-1]] ^ 1
    planted = {k: v for k, v in add.items()}
    for k, v in add.items():
        header.append(k)
        vals = np.column_stack([vals, v.astype(np.int64)])
        have = np.column_stack([have, np.ones(vals.shape[0], dtype=bool)])
    desc = {"model:PLANT_lin": "model:PLANT_lin = %s + 2*%s" % (header[a], header[b]),
            "model:PLANT_approx": "model:PLANT_approx = %s - 3*%s + U{-1,0,1}" % (header[a], header[b])}
    if "hand:PLANT_xor" in add:
        desc["hand:PLANT_xor"] = "hand:PLANT_xor = %s ^ %s ^ 1" % (header[hb[0]], header[mb[-1]])
    return header, vals, have, desc


# ---------------------------------------------------------------- modular linear algebra
def nullity_vec(rows_mod, ncols):
    """rows_mod: list of lists mod P. Returns a nullspace basis (list of vectors mod P)."""
    m = [r[:] for r in rows_mod]
    piv_cols = []
    r = 0
    for c in range(ncols):
        pr = None
        for i in range(r, len(m)):
            if m[i][c]:
                pr = i
                break
        if pr is None:
            continue
        m[r], m[pr] = m[pr], m[r]
        inv = pow(m[r][c], P - 2, P)
        m[r] = [(x * inv) % P for x in m[r]]
        for i in range(len(m)):
            if i != r and m[i][c]:
                f = m[i][c]
                m[i] = [(x - f * y) % P for x, y in zip(m[i], m[r])]
        piv_cols.append(c)
        r += 1
        if r == len(m):
            break
    free = [c for c in range(ncols) if c not in piv_cols]
    basis = []
    for fc in free:
        v = [0] * ncols
        v[fc] = 1
        for i, pc in enumerate(piv_cols):
            v[pc] = (-m[i][fc]) % P
        basis.append(v)
    return basis


def ratrec(a, bound=CMAX):
    """rational reconstruction of a mod P: (num, den) with |num| <= bound*2^14, 0 < den <= bound, or None"""
    r0, r1 = P, a % P
    s0, s1 = 0, 1
    nb = bound << 14
    while r1 > nb:
        q = r0 // r1
        r0, r1 = r1, r0 - q * r1
        s0, s1 = s1, s0 - q * s1
    if s1 == 0 or abs(s1) > bound:
        return None
    if s1 < 0:
        return -r1, -s1
    return r1, s1


def lift(v):
    """null vector mod P (coefficients of columns only) -> small integer vector or None"""
    j0 = next(i for i, x in enumerate(v) if x)
    inv = pow(v[j0], P - 2, P)
    fr = []
    for x in v:
        x = (x * inv) % P
        rr = ratrec(x)
        if rr is None:
            return None
        fr.append(rr)
    L = 1
    for _, d in fr:
        L = L * d // math.gcd(L, d)
    ints = [n * (L // d) for n, d in fr]
    g = 0
    for x in ints:
        g = math.gcd(g, x)
    ints = [x // g for x in ints]
    if any(abs(x) > CMAX for x in ints):
        return None
    if next(x for x in ints if x) < 0:
        ints = [-x for x in ints]
    return ints


def verify_exact(cols, coefs, X):
    """c0 from row 0, then check sum(ci*xi) + c0 == 0 mod 2^64 on all rows. Returns c0 or None."""
    acc = np.zeros(X.shape[0], dtype=np.int64)
    with np.errstate(over="ignore"):
        for c, j in zip(coefs, cols):
            acc = acc + np.int64(c) * X[:, j]
    c0 = -int(acc[0])
    with np.errstate(over="ignore"):
        ok = np.all(acc + np.int64(s64(c0)) == 0)
    return s64(c0) if ok else None


class Span:
    """incremental basis (mod P) of relation coefficient vectors over the group representatives, so that only
    relations NOT implied by the ones already listed (smaller ones first) are reported"""

    def __init__(self):
        self.rows = {}  # pivot -> normalized row (dict col -> coef)

    def reduce(self, v):
        v = {c: x % P for c, x in v.items() if x % P}
        changed = True
        while changed:
            changed = False
            for c in sorted(v):
                if c in self.rows and v.get(c):
                    f = v[c]
                    for cc, x in self.rows[c].items():
                        v[cc] = (v.get(cc, 0) - f * x) % P
                    v = {cc: x for cc, x in v.items() if x}
                    changed = True
                    break
        return v

    def add(self, v):
        """True if v is independent (then it is added)"""
        r = self.reduce(v)
        if not r:
            return False
        piv = min(r)
        inv = pow(r[piv], P - 2, P)
        row = {c: (x * inv) % P for c, x in r.items()}
        for p2, rw in list(self.rows.items()):
            if rw.get(piv):
                f = rw[piv]
                nr = {c: (rw.get(c, 0) - f * row.get(c, 0)) % P for c in set(rw) | set(row)}
                self.rows[p2] = {c: x for c, x in nr.items() if x}
        self.rows[piv] = row
        return True


# ---------------------------------------------------------------- mining one regime
class Miner:
    def __init__(self, names, X, proof, label, deadline):
        self.names, self.X, self.proof, self.label, self.deadline = names, X, proof, label, deadline
        self.n = X.shape[0]

    def run(self):
        names, X = self.names, self.X
        k = len(names)
        self.const = [j for j in range(k) if np.all(X[:, j] == X[0, j])]
        cset = set(self.const)
        live = [j for j in range(k) if j not in cset]
        # affine groups: x == +-y + c
        groups = defaultdict(list)
        with np.errstate(over="ignore"):
            for j in live:
                d = X[:, j] - X[0, j]
                key = min(d.tobytes(), (-d).tobytes())
                groups[key].append(j)
        self.groups = list(groups.values())
        self.rep = [g[0] for g in self.groups]
        self.gside = []
        for g in self.groups:
            s = {side(names[j]) for j in g}
            self.gside.append({"in"} if "in" in s else s)
        self.gof = {}
        for gi, g in enumerate(self.groups):
            for j in g:
                self.gof[j] = gi
        self.equalities()
        self.span = Span()
        self.lin_implied = 0
        self.apx_implied = 0
        self.linear()
        self.approximate()
        self.xor()

    # -- equalities
    def equalities(self):
        names, X = self.names, self.X
        asserted = set(ASSERTED.get(self.proof, []))
        self.eq = []
        for gi, g in enumerate(self.groups):
            sides = {side(names[j]) for j in g}
            if not {"hand", "model"} <= sides:
                continue
            # exact classes inside the group
            r = g[0]
            rel = []
            with np.errstate(over="ignore"):
                for j in g:
                    if np.array_equal(X[:, j], X[:, r]):
                        rel.append((j, 1, 0))
                    elif np.array_equal(X[:, j], -X[:, r]):
                        rel.append((j, -1, 0))
                    elif np.all(X[:, j] - X[:, r] == X[0, j] - X[0, r]):
                        rel.append((j, 1, int(X[0, j] - X[0, r])))
                    else:
                        rel.append((j, -1, int(X[0, j] + X[0, r])))
            if "in" in sides:
                cat = "by-construction"
            elif any(names[j] in asserted for j in g):
                cat = "asserted"
            else:
                cat = "beyond-asserted"
            kinds = sorted({("equal" if (s == 1 and c == 0) else "negation" if c == 0 else "offset" if s == 1
                             else "neg+offset") for _, s, c in rel if True})
            self.eq.append({"category": cat, "regime": self.label, "rows": self.n,
                            "columns": [names[j] for j in g],
                            "form": ["%s = %s%s%s" % (names[j], "" if s == 1 else "-", names[r],
                                                      "" if c == 0 else " %+d" % c) for j, s, c in rel[1:]],
                            "kinds": kinds})

    def crossness(self, gis):
        s = set()
        pure_h = pure_m = False
        for gi in gis:
            gs = self.gside[gi]
            s |= gs
            pure_h |= gs == {"hand"}
            pure_m |= gs == {"model"}
        if not {"hand", "model"} <= s:
            return None
        return "pure" if (pure_h and pure_m) else "via-shared-group"

    def describe(self, cols, coefs, c0):
        terms = []
        for c, j in zip(coefs, cols):
            terms.append("%s%s" % ("" if c == 1 else "-" if c == -1 else "%d*" % c, self.names[j]))
        s = " + ".join(terms).replace("+ -", "- ")
        if c0:
            s += " %+d" % c0
        return s + " = 0"

    # -- exact linear relations (pairs with |c| > 1 and triples) among group representatives
    def linear(self):
        X, reps = self.X, self.rep
        self.lin = []
        self.lin_dim = 0
        if len(reps) < 2:
            return
        rng = random.Random(7)
        ns = min(self.n, len(reps) + 40)
        sample = rng.sample(range(self.n), ns)
        rows_mod = [[int(X[i, j]) % P for j in reps] + [1] for i in sample]
        basis = nullity_vec(rows_mod, len(reps) + 1)
        self.lin_dim = len(basis)
        if not basis:
            return
        support = sorted({c for v in basis for c, x in enumerate(v[:-1]) if x})
        small = sample[:12]
        found = set()
        for size in (2, 3):
            for S in itertools.combinations(support, size):
                if time.time() > self.deadline:
                    self.lin_truncated = True
                    return
                rm = [[int(X[i, reps[c]]) % P for c in S] + [1] for i in small]
                if not nullity_vec(rm, size + 1):
                    continue
                rm = [[int(X[i, reps[c]]) % P for c in S] + [1] for i in sample]
                nb = nullity_vec(rm, size + 1)
                for v in nb:
                    if any(x == 0 for x in v[:-1]):
                        continue  # a sub-relation (found at a smaller size)
                    coefs = lift(v[:-1])
                    if coefs is None:
                        continue
                    cols = [reps[c] for c in S]
                    if size == 2 and abs(coefs[0]) == abs(coefs[1]):
                        continue  # affine equalities are reported as such
                    c0 = verify_exact(cols, coefs, X)
                    if c0 is None:
                        continue
                    key = (tuple(cols), tuple(coefs))
                    if key in found:
                        continue
                    found.add(key)
                    if not self.span.add({self.gof[j]: c for j, c in zip(cols, coefs)}):
                        self.lin_implied += 1
                        continue
                    cr = self.crossness([self.gof[j] for j in cols])
                    if cr is None:
                        continue
                    self.lin.append(self.rel_record(cols, coefs, c0, cr, exact=True))

    def rel_record(self, cols, coefs, c0, cr, exact, resid=None):
        rec = {"regime": self.label, "rows": self.n, "crossness": cr, "columns": [self.names[j] for j in cols],
               "coefficients": coefs, "constant": c0, "relation": self.describe(cols, coefs, c0),
               "aliases": {self.names[j]: [self.names[a] for a in self.groups[self.gof[j]] if a != j][:12]
                           for j in cols}}
        if resid is not None:
            rec["residual_hist"] = resid
        return rec

    # -- approximate relations: m*x ~ a*y + b*z + c0 with residual in [-2, 2]
    def approximate(self):
        X = self.X
        self.approx = []
        cand = [r for r in self.rep if int(X[:, r].max()) - int(X[:, r].min()) > 64]
        if len(cand) < 2:
            return
        rng = np.random.default_rng(11)
        samp = rng.choice(self.n, size=min(self.n, 96), replace=False)
        F = X[samp][:, cand].astype(np.float64)
        Xc = X[:, cand]
        seen = set()
        exact_keys = {tuple(sorted(r["columns"])) for r in self.lin}
        combos = [(i,) for i in range(len(cand))] + list(itertools.combinations(range(len(cand)), 2))
        for comb in combos:
            if time.time() > self.deadline:
                self.approx_truncated = True
                return
            A = np.column_stack([F[:, list(comb)], np.ones(len(samp))])
            coef, *_ = np.linalg.lstsq(A, F, rcond=None)
            for xi in range(len(cand)):
                if xi in comb:
                    continue
                for m in (1, 2, 3, 4):
                    ab = np.rint(coef[:-1, xi] * m)
                    if np.any(ab == 0) or np.any(np.abs(ab) > CMAX):
                        continue
                    # residual on the sample first (wrapping int64 arithmetic = Z_{2^64})
                    with np.errstate(over="ignore"):
                        r = np.int64(m) * X[samp, cand[xi]]
                        for a, ci in zip(ab, comb):
                            r = r - np.int64(int(a)) * X[samp, cand[ci]]
                    if int(r.max()) - int(r.min()) > 4:
                        continue
                    with np.errstate(over="ignore"):
                        r = np.int64(m) * Xc[:, xi]
                        for a, ci in zip(ab, comb):
                            r = r - np.int64(int(a)) * Xc[:, ci]
                    lo, hi = int(r.min()), int(r.max())
                    if hi - lo > 4:
                        continue
                    c0 = (lo + hi) // 2
                    res = r - np.int64(c0)
                    if not np.any(res):
                        continue  # exact: reported (or not cross) by the exact search
                    cols = [cand[xi]] + [cand[ci] for ci in comb]
                    coefs = [m] + [-int(a) for a in ab]
                    g = 0
                    for c in coefs:
                        g = math.gcd(g, c)
                    # every term must matter: its range must exceed the residual band
                    if any(int(Xc[:, ci].max()) - int(Xc[:, ci].min()) <= 4 for ci in [xi] + list(comb)):
                        continue
                    key = tuple(sorted(cols))
                    if key in seen or key in exact_keys:
                        continue
                    seen.add(key)
                    if not self.span.add({self.gof[j]: c for j, c in zip(cols, coefs)}):
                        self.apx_implied += 1
                        continue
                    cr = self.crossness([self.gof[j] for j in cols])
                    if cr is None:
                        continue
                    vals, cnt = np.unique(res, return_counts=True)
                    hist = {int(v): int(c) for v, c in zip(vals, cnt)}
                    self.approx.append(self.rel_record(cols, coefs, -c0, cr, exact=False, resid=hist))
                    break

    # -- XOR relations over GF(2)
    def xor(self):
        X = self.X
        self.xr = []
        bools = [r for r in self.rep if set(np.unique(X[:, r]).tolist()) <= {0, 1}]
        self.nbool = len(bools)
        bits = {r: int("".join("1" if v else "0" for v in X[:, r]), 2) for r in bools}
        ones = (1 << self.n) - 1
        for size in (3, 4):  # pairs are affine equalities (x == y or x == 1 - y)
            for S in itertools.combinations(bools, size):
                v = 0
                for r in S:
                    v ^= bits[r]
                if v == 0 or v == ones:
                    cr = self.crossness([self.gof[j] for j in S])
                    if cr is None:
                        continue
                    self.xr.append({"regime": self.label, "rows": self.n, "crossness": cr,
                                    "columns": [self.names[j] for j in S], "rhs": 0 if v == 0 else 1,
                                    "relation": " ^ ".join(self.names[j] for j in S) + " = %d" % (0 if v == 0 else 1)})


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("csv")
    ap.add_argument("proof")
    ap.add_argument("outdir")
    ap.add_argument("--plant", action="store_true")
    ap.add_argument("--time-cap", type=float, default=300.0)
    a = ap.parse_args()
    t0 = time.time()
    header, vals, have = load(a.csv)
    planted = {}
    if a.plant:
        header, vals, have, planted = plant(header, vals, have)
    n, k = vals.shape
    # regimes
    masks = {}
    for j in range(k):
        masks.setdefault(have[:, j].tobytes(), have[:, j])
    regimes = []
    for key, m in masks.items():
        rows = np.nonzero(m)[0]
        if len(rows) < 200:
            continue
        cols = [j for j in range(k) if have[rows, j].all()]
        label = "all rows" if len(rows) == n else "rows where %s is present" % next(
            header[j] for j in range(k) if have[:, j].tobytes() == key)
        regimes.append((len(rows), label, rows, cols))
    regimes.sort(key=lambda r: -r[0])
    out = {"proof": a.proof, "csv": os.path.basename(a.csv), "rows": n,
           "columns": {s: sum(1 for h in header if side(h) == s) for s in ("in", "hand", "model")},
           "regimes": [], "equalities": [], "linear": [], "approximate": [], "xor": [], "planted": planted}
    seen_lin, seen_apx, seen_xor = set(), set(), set()
    seen_pairs = set()
    deadline_all = t0 + a.time_cap

    def holds(rows, cols, coefs, c0, approx=False):
        """does sum(c*col) + c0 == 0 (resp. lie in [-2, 2]) on these rows, mod 2^64?"""
        idx = [header.index(c) for c in cols]
        if not have[np.ix_(rows, idx)].all():
            return False
        acc = np.full(len(rows), np.int64(c0))
        with np.errstate(over="ignore"):
            for c, j in zip(coefs, idx):
                acc = acc + np.int64(c) * vals[rows, j]
        return bool(np.all(np.abs(acc) <= 2)) if approx else bool(np.all(acc == 0))

    def mine(nrows, label, rows, cols, parent_rows, per):
        names = [header[j] for j in cols]
        mn = Miner(names, vals[np.ix_(rows, cols)], a.proof, label, time.time() + per)
        mn.run()
        out["regimes"].append({"label": label, "rows": int(nrows), "columns": len(cols), "constant": len(mn.const),
                               "groups": len(mn.groups),
                               "groups_by_side": {k: sum(1 for g in mn.gside if "/".join(sorted(g)) == k)
                                                  for k in ("in", "hand", "model", "hand/model")},
                               "hand_only_groups": [names[mn.groups[i][0]] for i, g in enumerate(mn.gside) if g == {"hand"}],
                               "model_only_groups": [names[mn.groups[i][0]] for i, g in enumerate(mn.gside) if g == {"model"}],
                               "nullspace_dim_mod_p": mn.lin_dim, "bool_groups": mn.nbool,
                               "linear_implied_skipped": mn.lin_implied, "approx_implied_skipped": mn.apx_implied,
                               "linear_search_truncated": getattr(mn, "lin_truncated", False),
                               "approx_search_truncated": getattr(mn, "approx_truncated", False)})
        for e in mn.eq:
            # report only hand/model pairs not already equal (up to +-, offset) in a larger regime
            cols_e = e["columns"]
            new_pairs = {(h, m) for h in cols_e if side(h) == "hand" for m in cols_e if side(m) == "model"} - seen_pairs
            if parent_rows is not None:
                new_pairs = {(h, m) for h, m in new_pairs
                             if not (holds(parent_rows, [h, m], [1, -1], 0) or holds(parent_rows, [h, m], [1, 1], 0))}
            if not new_pairs:
                continue
            seen_pairs.update(new_pairs)
            e["conditional"] = parent_rows is not None
            out["equalities"].append(e)
        for lst, seen, dst in ((mn.lin, seen_lin, "linear"), (mn.approx, seen_apx, "approximate"),
                               (mn.xr, seen_xor, "xor")):
            for r in lst:
                key = (tuple(r["columns"]), tuple(r.get("coefficients", ())))
                if key in seen:
                    continue
                if parent_rows is not None and dst != "xor" and holds(parent_rows, r["columns"], r["coefficients"],
                                                                     r["constant"], approx=(dst == "approximate")):
                    continue  # not conditional: holds on the parent regime too
                seen.add(key)
                r["conditional"] = parent_rows is not None
                out[dst].append(r)
        return mn

    nmain = len(regimes)
    all_rows = regimes[0][2] if regimes and regimes[0][0] == n else None
    for nrows, label, rows, cols in regimes:
        mn = mine(nrows, label, rows, cols, None if nrows == n else all_rows, max(20.0, 0.4 * a.time_cap / nmain))
        # conditional regimes: split on every Boolean group of this regime
        bools = [mn.names[r] for r in mn.rep if set(np.unique(mn.X[:, r]).tolist()) <= {0, 1}]
        for b in bools:
            jb = header.index(b)
            for v in (0, 1):
                if time.time() > deadline_all:
                    out["conditional_truncated"] = True
                    break
                sub = rows[vals[rows, jb] == v]
                if len(sub) < 200 or len(sub) == len(rows):
                    continue
                scols = [j for j in range(k) if have[sub, j].all()]
                mine(len(sub), "%s; and %s == %d" % (label, b, v), sub, scols, rows, 8.0)
    out["seconds"] = round(time.time() - t0, 1)
    def c2(lst):
        d = defaultdict(int)
        for r in lst:
            d["%s%s" % ("conditional " if r.get("conditional") else "", r["crossness"])] += 1
        return dict(d)

    cnt = defaultdict(int)
    for e in out["equalities"]:
        cnt["%s%s" % ("conditional " if e.get("conditional") else "", e["category"])] += 1
    out["counts"] = {"cross_equality_classes": dict(cnt), "linear": c2(out["linear"]),
                     "approximate": c2(out["approximate"]), "xor": c2(out["xor"])}
    tag = a.proof + ("-planted" if a.plant else "")
    with open(os.path.join(a.outdir, "relations-%s.json" % tag), "w") as f:
        json.dump(out, f, indent=1)
    with open(os.path.join(a.outdir, "relations-%s.md" % tag), "w") as f:
        f.write(render(out))
    print(json.dumps({"proof": tag, "counts": out["counts"], "seconds": out["seconds"],
                      "regimes": out["regimes"]}, indent=None))


def render(o):
    L = ["# Relations mined for %s%s" % (o["proof"], " (PLANTED sanity run)" if o["planted"] else ""), "",
         "Trace `%s`: %d rows; columns in/hand/model = %d/%d/%d. Mining time %.1f s." % (
             o["csv"], o["rows"], o["columns"]["in"], o["columns"]["hand"], o["columns"]["model"], o["seconds"]), ""]
    if o["planted"]:
        L += ["Planted columns:", ""] + ["- `%s`" % v for v in o["planted"].values()] + [""]
    L += ["## Regimes", "", "| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |",
          "|---|---|---|---|---|---|---|"]
    for r in o["regimes"]:
        L.append("| %s | %d | %d | %d | %d | %d | %d |" % (r["label"], r["rows"], r["columns"], r["constant"],
                                                         r["groups"], r["nullspace_dim_mod_p"], r["bool_groups"]))
    c = o["counts"]
    for r in o["regimes"]:
        L += ["", "Regime %s: affine groups by side %s." % (r["label"], json.dumps(r["groups_by_side"])),
              "hand-only groups: " + (", ".join("`%s`" % x for x in r["hand_only_groups"]) or "none"),
              "model-only groups: " + (", ".join("`%s`" % x for x in r["model_only_groups"]) or "none")]
    L += ["", "## Counts", "",
          "- cross equality classes (x = ±y + c across hand/model): %s" % json.dumps(c["cross_equality_classes"]),
          "- cross exact linear relations (not plain equalities): %s" % json.dumps(c["linear"]),
          "- cross APPROXIMATE relations (residual in [-2, 2], not exact): %s" % json.dumps(c["approximate"]),
          "- cross XOR relations: %s" % json.dumps(c["xor"]), "",
          "`pure`: the relation involves a group with only hand columns and a group with only model columns. "
          "`via-shared-group`: it is cross only because one of its groups already contains a hand and a model column "
          "(a one-sided relation restated through a known cross equality).", ""]
    for cat in ("beyond-asserted", "asserted", "by-construction"):
        es = [e for e in o["equalities"] if e["category"] == cat]
        L += ["## Cross equality classes: %s (%d)" % (cat, len(es)), ""]
        for e in es:
            L.append("- [%s%s, %d rows] %s" % ("CONDITIONAL: " if e.get("conditional") else "", e["regime"], e["rows"],
                                               "; ".join("`%s`" % s for s in e["form"])))
        L.append("")
    for key, title in (("linear", "Exact linear relations"), ("approximate", "APPROXIMATE relations (not exact)"),
                       ("xor", "XOR relations")):
        rs = sorted(o[key], key=lambda r: (r["crossness"] != "pure", len(r["columns"])))
        L += ["## %s (%d)" % (title, len(rs)), ""]
        for r in rs:
            extra = ""
            if "residual_hist" in r:
                extra = " residual histogram %s" % json.dumps(r["residual_hist"])
            L.append("- [%s, %s%s, %d rows] `%s`%s" % (r["crossness"], "CONDITIONAL: " if r.get("conditional") else "",
                                                     r["regime"], r["rows"], r["relation"], extra))
            for col, al in r.get("aliases", {}).items():
                if al:
                    L.append("    - `%s` aliases: %s" % (col, ", ".join("`%s`" % x for x in al)))
        L.append("")
    return "\n".join(L)


if __name__ == "__main__":
    main()
