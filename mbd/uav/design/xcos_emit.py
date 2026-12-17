"""Emit a Scilab script that builds an X2C Xcos diagram from an x2cgraph.Graph.

Each graph scope ("est", "est/ekf", ...) becomes an Xcos superblock; signals that cross scope
boundaries are routed through superblock ports (IN_f / OUT_f). Every block with a clock input gets
a CLKFROM tied to a global CLKGOTO driven by one CLOCK_c at the model sample time.
"""
import math

from x2cgraph import SPECS, INIT_HANDLING

LIBSCI = r'''
function b = x2c_mk(fn, impl, names, vals, label)
  execstr("b = " + fn + "(""define"");");
  e = b.graphics.exprs;
  e(7) = impl;
  p0 = find(e == "parameter"); p0 = p0(1);
  for k = 1:size(names, "*")
    idx = find(e(p0+1:$) == names(k)) + p0;
    if idx == [] then error("x2c_mk: no parameter " + names(k) + " in " + fn); end
    e(idx(1) + 1) = vals(k);
  end
  b.graphics.exprs = e;
  %scicos_prob = %f;
  execstr("b = " + fn + "(""set"", b);");
  e = b.graphics.exprs; e(4) = label; e(5) = label; b.graphics.exprs = e;
  b.graphics.id = label;
endfunction
function d = x2c_lnk(d, a, pa, b, pb, xy)
  n = size(d.objs) + 1;
  d.objs(n) = scicos_link(xx=xy(:,1), yy=xy(:,2), ct=[1,1], from=[a,pa,0], to=[b,pb,1]);
endfunction
function d = x2c_elnk(d, a, b, xy)
  n = size(d.objs) + 1;
  d.objs(n) = scicos_link(xx=xy(:,1), yy=xy(:,2), ct=[5,-1], from=[a,1,0], to=[b,1,1]);
endfunction
function clk = x2c_clock(Ts)
  clk = CLOCK_c("define");
  for k = 1:size(clk.model.rpar.objs)
    o = clk.model.rpar.objs(k);
    if typeof(o) == "Block" then
      if o.gui == "EVTDLY_c" then
        o.graphics.exprs = [string(Ts); "0"]; o.model.rpar = [Ts; 0]; o.model.firing = 0;
        clk.model.rpar.objs(k) = o;
      end
    end
  end
  clk.graphics.exprs = [string(Ts); "0"];
endfunction
function f = x2c_clkfrom()
  f = CLKFROM("define"); f.graphics.exprs = "Ts"; f.model.opar = list("Ts"); f.graphics.sz = [20 20];
endfunction
function b = x2c_port(kind, k)
  execstr("b = " + kind + "(""define"");");
  b.graphics.exprs = string(k); b.model.ipar = k; b.graphics.sz = [20 20];
endfunction
function sb = x2c_super(d, nin, nout, label, clk)
  sb = SUPER_f("define");
  if clk then sb.model.evtin = 1; sb.graphics.pein = 0; else sb.model.evtin = []; sb.graphics.pein = []; end
  sb.model.rpar = d;
  sb.model.in = -ones(nin, 1); sb.model.in2 = ones(nin, 1); sb.model.intyp = ones(nin, 1);
  sb.model.out = -ones(nout, 1); sb.model.out2 = ones(nout, 1); sb.model.outtyp = ones(nout, 1);
  sb.graphics.pin = zeros(nin, 1); sb.graphics.pout = zeros(nout, 1);
  sb.graphics.in_implicit = emptystr(nin, 1) + "E"; sb.graphics.out_implicit = emptystr(nout, 1) + "E";
  sb.graphics.id = label; sb.model.label = label;
  sb.graphics.sz = [80, 20 * max(nin, nout, 2)];
endfunction
'''


def _fmt(v):
    if isinstance(v, bool):
        return "1" if v else "0"
    if isinstance(v, int):
        return str(v)
    r = repr(float(v))
    return r if ("e" in r or "." in r) else r + ".0"


def _params(b):
    names, vals = [], []
    for pname in SPECS[b.kind][2]:
        v = b.params[pname]
        if pname == "initHandling":
            v = INIT_HANDLING[v]
            vals.append(v)
        else:
            vals.append(_fmt(v))
        names.append(pname)
    return names, vals


def _sci_strs(xs):
    return "[" + ",".join('"' + x + '"' for x in xs) + "]" if xs else "[]"


class _Diagram:
    def __init__(self, path):
        self.path = path
        self.blocks = []          # graph blocks directly in this scope
        self.children = []        # child scope paths (ordered by first appearance)
        self.ins = []             # source blocks entering (ordered)
        self.outs = []            # source blocks leaving


def _prefixes(path):
    parts = path.split("/") if path else []
    return [""] + ["/".join(parts[:i + 1]) for i in range(len(parts))]


def emit(g, zcos_path):
    """Return Scilab source that builds `g` and saves it to zcos_path."""
    diags = {"": _Diagram("")}
    for b in g.blocks:
        for i, p in enumerate(_prefixes(b.scope)):
            if p not in diags:
                diags[p] = _Diagram(p)
                parent = _prefixes(b.scope)[i - 1]
                diags[parent].children.append(p)
        diags[b.scope].blocks.append(b)

    # port requirements: for each (sink scope, source block) pair
    for b in g.blocks:
        for s in b.inputs:
            src = s.block
            sink_pref, src_pref = set(_prefixes(b.scope)), set(_prefixes(src.scope))
            for p in _prefixes(b.scope):
                if p not in src_pref and src not in diags[p].ins:
                    diags[p].ins.append(src)
            for p in _prefixes(src.scope):
                if p not in sink_pref and src not in diags[p].outs:
                    diags[p].outs.append(src)

    def needs_clock(p):
        return any(SPECS[b.kind][3] for b in g.blocks if b.scope == p or b.scope.startswith(p + "/"))

    lines = [LIBSCI, "loadXcosLibs(); loadScicos();"]
    counter = [0]

    def build(path):
        """Emit code building diagram `path` into variable d<id>; return its variable name."""
        D = diags[path]
        child_vars = {c: build(c) for c in D.children}
        counter[0] += 1
        dv = f"d{counter[0]}"
        lines.append(f"// ---- scope '{path or '<root>'}'")
        lines.append(f"{dv} = scicos_diagram(); {dv}.props.title = \"{path.split('/')[-1] if path else g.name}\";")
        idx = {}          # key -> object index; keys: ('blk', id), ('sb', path), ('in', k), ('out', k)
        geom = {}         # key -> (x, y, w, h)
        n = [0]

        def put(key, expr, w, h):
            n[0] += 1
            idx[key] = n[0]
            lines.append(f"o = {expr}; o.graphics.sz = [{w} {h}]; {dv}.objs({n[0]}) = o;")
            geom[key] = [0, 0, w, h]
            return n[0]

        for k, src in enumerate(D.ins, 1):
            put(("in", k), f'x2c_port("IN_f", {k})', 20, 20)
        for b in D.blocks:
            nin = max(len(b.inputs), 1)
            h = 40 if nin <= 2 else 20 * nin
            names, vals = _params(b)
            put(("blk", id(b)), f'x2c_mk("x2c_{b.kind}", "{b.impl}", {_sci_strs(names)}, {_sci_strs(vals)}, '
                                f'"{b.label}")', 50, h)
        for c in D.children:
            C = diags[c]
            put(("sb", c), f'x2c_super({child_vars[c]}, {len(C.ins)}, {len(C.outs)}, "{c.split("/")[-1]}", '
                           f'{"%t" if needs_clock(c) else "%f"})', 90, 20 * max(len(C.ins), len(C.outs), 2))
        for k, src in enumerate(D.outs, 1):
            put(("out", k), f'x2c_port("OUT_f", {k})', 20, 20)

        def source(src):
            if src.scope == path:
                return idx[("blk", id(src))], 1
            for c in D.children:
                if src.scope == c or src.scope.startswith(c + "/"):
                    return idx[("sb", c)], diags[c].outs.index(src) + 1
            return idx[("in", D.ins.index(src) + 1)], 1

        sinks = []
        for b in D.blocks:
            for i, s in enumerate(b.inputs, 1):
                sinks.append((s.block, idx[("blk", id(b))], i))
        for c in D.children:
            for i, s in enumerate(diags[c].ins, 1):
                sinks.append((s, idx[("sb", c)], i))
        for k, s in enumerate(D.outs, 1):
            sinks.append((s, idx[("out", k)], 1))

        # layout: column = longest path from the diagram's sources
        objs = list(idx.keys())
        preds = {key: [] for key in objs}
        key_of = {v: k for k, v in idx.items()}
        for src, oi, _ in sinks:
            si, _ = source(src)
            preds[key_of[oi]].append(key_of[si])
        col = {}

        def depth(key, stack=()):
            if key in col:
                return col[key]
            if key[0] == "in":
                col[key] = 0
                return 0
            if key in stack:
                return 0
            ps = [p for p in preds[key] if not (p[0] == "blk" and _is_lb(p, D))]
            col[key] = 1 + max((depth(p, stack + (key,)) for p in ps), default=-1)
            return col[key]

        for key in objs:
            depth(key)
        maxc = max(col.values()) if col else 0
        for key in objs:
            if key[0] == "out":
                col[key] = maxc + 1
        rows = {}
        for key in objs:
            c = col[key]
            y = rows.get(c, 0)
            x0 = 160 * c
            w, h = geom[key][2], geom[key][3]
            geom[key][0], geom[key][1] = x0, -y - h
            rows[c] = y + h + 40
            lines.append(f"{dv}.objs({idx[key]}).graphics.orig = [{x0} {-y - h}];")

        # clocks: the root has the CLOCK_c, a superblock gets it on its event input (CLKINV_f, as in
        # X2C's own demo models); within each diagram a local CLKGOTO/CLKFROM pair fans it out
        targets = [("blk", id(b)) for b in D.blocks if SPECS[b.kind][3]]
        targets += [("sb", c) for c in D.children if needs_clock(c)]
        if targets:
            n[0] += 1
            ci = n[0]
            if path == "":
                lines.append(f"o = x2c_clock({g.Ts!r}); o.graphics.sz = [40 40]; o.graphics.orig = [-200 200]; {dv}.objs({ci}) = o;")
            else:
                lines.append(f'o = CLKINV_f("define"); o.graphics.exprs = "1"; o.model.ipar = 1; o.graphics.sz = [20 20]; '
                             f'o.graphics.orig = [-200 200]; {dv}.objs({ci}) = o;')
            n[0] += 1
            gi = n[0]
            lines.append('o = CLKGOTO("define"); o.graphics.exprs = ["Ts"; "1"]; o.model.opar = list("Ts"); '
                         f'o.model.ipar = 1; o.graphics.sz = [30 20]; o.graphics.orig = [-200 120]; {dv}.objs({gi}) = o;')
            lines.append(f"{dv} = x2c_elnk({dv}, {ci}, {gi}, [-180 200; -185 140]);")
            n[0] += 1  # the link object
            for key in targets:
                n[0] += 1
                x, y, w, h = geom[key]
                lines.append(f"o = x2c_clkfrom(); o.graphics.orig = [{x + 15} {y + h + 15}]; {dv}.objs({n[0]}) = o;")
                lines.append(f"{dv} = x2c_elnk({dv}, {n[0]}, {idx[key]}, [{x + 25} {y + h + 15}; {x + 25} {y + h}]);")
                n[0] += 1
        if path == "":
            n[0] += 1
            lines.append(f'o = x2c_ModelTransformation("define"); o.graphics.sz = [60 40]; o.graphics.orig = [-320 200]; {dv}.objs({n[0]}) = o;')
        def port_xy(key, k, nports, out):
            x, y, w, h = geom[key]
            py = y + h - (k - 0.5) * h / max(nports, 1)
            return (x + w if out else x), py

        for src, oi, i in sinks:
            si, so = source(src)
            skey, dkey = key_of[si], key_of[oi]
            nout = len(diags[skey[1]].outs) if skey[0] == "sb" else 1
            nin = (len(diags[dkey[1]].ins) if dkey[0] == "sb" else
                   max(len(next(b for b in D.blocks if id(b) == dkey[1]).inputs), 1) if dkey[0] == "blk" else 1)
            x1, y1 = port_xy(skey, so, nout, True)
            x2, y2 = port_xy(dkey, i, nin, False)
            lines.append(f"{dv} = x2c_lnk({dv}, {si}, {so}, {oi}, {i}, [{x1} {y1}; {x2} {y2}]);")

        return dv

    root = build("")
    lines.append(f'{root}.props.tf = 100000;')
    lines.append(f'scs_m = {root};')
    lines.append(f'xcosDiagramToScilab("{zcos_path}", scs_m);')
    lines.append('mprintf("SAVED %s\\n", "' + zcos_path + '");')
    return "\n".join(lines) + "\n"


def _is_lb(key, D):
    for b in D.blocks:
        if id(b) == key[1]:
            return b.kind == "LoopBreaker"
    return False


def stats(g):
    scopes = sorted({b.scope for b in g.blocks})
    return {s or "<root>": sum(1 for b in g.blocks if b.scope == s) for s in scopes}


if __name__ == "__main__":
    import sys
    import uav_ctrl
    g, _, _ = uav_ctrl.build()
    src = emit(g, "/tmp/x.zcos")
    print(f"{len(src.splitlines())} lines;", stats(g))
    sys.exit(0 if math.isfinite(len(src)) else 1)
