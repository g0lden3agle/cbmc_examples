#!/usr/bin/env python3
"""Regenerate the X2C model and its C code from uav_ctrl.py.

    python3 gen_x2c.py            # build .zcos, transform, generate C into ../generated
    python3 gen_x2c.py --zcos     # only (re)build ../model/uav_ctrl.zcos

Steps:
  1. uav_ctrl.build() -> Scilab script (../model/build_uav_ctrl.sce) -> headless Scilab saves the .zcos
  2. add Xcos "#identifier" label cells so block/superblock names show in the Xcos editor
  3. Scilab opens the diagram in Xcos (a window appears briefly: X2C's transformation reads the
     diagram from the Xcos editor), runs X2C's ModelTransformation, writes the model XML next to
     the .zcos and the C code (X2C.c/.h, RamTable, FlashTable) into ../generated

Needs Scilab 6.1.1 with X2C set up (SCILAB env var, default
~/Documents/scilab-6.1.1.bin.linux-x86_64/scilab-6.1.1/bin/scilab-adv-cli). X2C_ROOT (default ~/Documents/X2C)
is passed to Scilab as X2C_Root. Scilab 2027 does not work: X2C's transformation calls an Xcos method whose
signature changed (NoSuchMethodError on getOrCreateCellIdentifier).
The X2C GUI flow (open .zcos, "transform X2C Model", Communicator "Create Code") gives the same files.
"""
import argparse
import os
import re
import subprocess
import sys
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
MODEL_DIR = os.path.abspath(os.path.join(HERE, "..", "model"))
GEN_DIR = os.path.abspath(os.path.join(HERE, "..", "generated"))
SCILAB = os.environ.get("SCILAB", os.path.expanduser(
    "~/Documents/scilab-6.1.1.bin.linux-x86_64/scilab-6.1.1/bin/scilab-adv-cli"))
X2C_ROOT = os.environ.get("X2C_ROOT", os.path.expanduser("~/Documents/X2C"))
sys.path.insert(0, HERE)

import uav_ctrl          # noqa: E402
import xcos_emit         # noqa: E402

CODEGEN_SCE = r'''
cd("{model_dir}");
xcos("{zcos}");
sleep(5000);
jimport("at.lcm.x2c.scilab.xcos.ModelTransformation");
jimport("at.lcm.x2c.core.structure.ModelWriterOptions");
jimport("java.io.File");
am = jinvoke(ModelTransformation, "transform_diagamWTitle", "{title}");
m = jinvoke(am, "getModel");
mprintf("X2C model sample time: %g\n", jinvoke(m, "getSampleTime"));
jinvoke(m, "writeToXml", "{model_dir}");
o = jnewInstance(ModelWriterOptions);
jinvoke(o, "setWorkDirectory", jnewInstance(File, "{gen_dir}"));
jinvoke(m, "writeCCode", o);
mprintf("CODEGEN DONE\n");
'''


def run_scilab(script_path, expect):
    print(f"+ scilab {os.path.basename(script_path)}")
    env = dict(os.environ, X2C_Root=X2C_ROOT)
    p = subprocess.run([SCILAB, "-nb", "-quit", "-f", script_path], stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, timeout=900, env=env)
    out = p.stdout + p.stderr
    if expect not in out:
        tail = "\n".join(out.splitlines()[-40:])
        sys.exit(f"Scilab step failed (no '{expect}'):\n{tail}")
    for line in out.splitlines():
        if line.startswith(("X2C model", "SAVED")) or "WARNING" in line and "sampleTime" not in line:
            print("  " + line)


def add_identifier_cells(zcos):
    """xcosDiagramToScilab keeps labels as the cell value only; Xcos shows them from a child
    '#identifier' cell, so add one per labelled block/superblock (same structure Xcos writes)."""
    z = zipfile.ZipFile(zcos)
    files = {n: z.read(n) for n in z.namelist()}
    infos = z.infolist()
    z.close()
    s = files["content.xml"].decode("utf-8")
    # depth-aware scan: superblocks nest their child diagram (and so other SuperBlocks) inside them
    out, pos, stack, added = [], 0, [], 0
    for m in re.finditer(r"<(/?)(BasicBlock|SuperBlock)\b([^>]*?)(/?)>", s):
        closing, tag, attrs, selfclose = m.groups()
        if not closing:
            if selfclose:
                continue
            bid = re.search(r' id="([^"]+)"', attrs).group(1)
            val = re.search(r' value="([^"]*)"', attrs)
            stack.append((tag, bid, val.group(1) if val else ""))
            continue
        tag_o, bid, val = stack.pop()
        assert tag_o == tag, (tag_o, tag)
        if not val or f'id="{bid}#identifier"' in s:
            continue
        out.append(s[pos:m.start()])
        out.append(f'<mxCell connectable="0" id="{bid}#identifier" parent="{bid}" style="noLabel=0;opacity=0;" '
                   f'value="{val}" vertex="1"><mxGeometry as="geometry" x="10.0" y="-14.0" '
                   f'width="0.0" height="0.0"/></mxCell>')
        pos = m.start()
        added += 1
    out.append(s[pos:])
    s = "".join(out)
    assert not stack
    # X2C's block "set" functions put an absolute path to the install's icon in each style; drop it so the
    # file doesn't depend on (or reveal) where X2C is installed. Xcos then draws plain labelled boxes.
    s = re.sub(r"image=file:[^;\"]*;?", "", s)
    files["content.xml"] = s.encode("utf-8")
    with zipfile.ZipFile(zcos, "w") as z:
        for i in infos:
            z.writestr(i, files[i.filename],
                       compress_type=zipfile.ZIP_STORED if i.filename == "mimetype" else zipfile.ZIP_DEFLATED)
    return added


GENERATED = ("X2C.c", "X2C.h", "RamTable.c", "RamTable.h", "FlashTable.c", "FlashTable.h")


def normalise_generated():
    for f in GENERATED:
        p = os.path.join(GEN_DIR, f)
        data = open(p, "rb").read().replace(b"\r\n", b"\n")
        open(p, "wb").write(data)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--zcos", action="store_true", help="only build the .zcos")
    a = ap.parse_args()
    os.makedirs(MODEL_DIR, exist_ok=True)
    os.makedirs(GEN_DIR, exist_ok=True)
    g, _, _ = uav_ctrl.build()
    zcos = os.path.join(MODEL_DIR, f"{g.name}.zcos")
    build_sce = os.path.join(MODEL_DIR, f"build_{g.name}.sce")
    with open(build_sce, "w") as f:
        f.write(f"// Generated by mbd/uav/design/gen_x2c.py from uav_ctrl.py -- do not edit.\n")
        f.write(xcos_emit.emit(g, zcos))
    if os.path.exists(zcos):
        os.remove(zcos)
    run_scilab(build_sce, "SAVED")
    print(f"  {add_identifier_cells(zcos)} label cells added to {os.path.relpath(zcos)}")
    if a.zcos:
        return
    for f in GENERATED:                      # only X2C's own outputs (leave e.g. editor swap files alone)
        if os.path.exists(os.path.join(GEN_DIR, f)):
            os.remove(os.path.join(GEN_DIR, f))
    cg = os.path.join(MODEL_DIR, "codegen.sce")
    with open(cg, "w") as f:
        f.write(f"// Generated by mbd/uav/design/gen_x2c.py -- do not edit.\n")
        f.write(CODEGEN_SCE.format(model_dir=MODEL_DIR, zcos=zcos, title=g.name, gen_dir=GEN_DIR))
    run_scilab(cg, "CODEGEN DONE")
    normalise_generated()
    missing = [f for f in GENERATED if not os.path.exists(os.path.join(GEN_DIR, f))]
    if missing:
        sys.exit(f"X2C did not write {missing}")
    print("  generated:", ", ".join(GENERATED))


if __name__ == "__main__":
    main()
