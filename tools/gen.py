"""Generate the practice files of a problem from its verified reference files.

A reference file marks the part the learner must write like this:

    // >>>
    ...verified reference code...
    // <<<
    // STUB: return {};

`mask` drops everything between the >>> / <<< markers and un-comments the
STUB lines, so the generated file still compiles and simply fails its checks.

Usage:
    python tools/gen.py <problem-dir> ...        e.g. problems/day01-1-*
    python tools/gen.py day <n>                  every problem of day n
    python tools/gen.py all                      every problem
"""

import glob
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STUB = re.compile(r"^(\s*)//\s?STUB:\s?(.*)$")


def mask(text):
    out = []
    skipping = False
    for line in text.split("\n"):
        stripped = line.strip()
        if stripped == "// >>>":
            skipping = True
            continue
        if stripped == "// <<<":
            skipping = False
            continue
        if skipping:
            continue
        m = STUB.match(line)
        if m:
            out.append(m.group(1) + m.group(2))
            continue
        out.append(line)
    return "\n".join(out)


def write_text(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def gen_problem(pdir):
    ref = os.path.join(pdir, "_reference")
    made = []
    for src in sorted(glob.glob(os.path.join(ref, "exercises", "*.cpp"))):
        with open(src, encoding="utf-8") as f:
            text = f.read()
        dst = os.path.join(pdir, "exercises", os.path.basename(src))
        write_text(dst, mask(text))
        made.append(os.path.relpath(dst, ROOT))
    ref_sol = os.path.join(ref, "solution.cpp")
    if os.path.exists(ref_sol):
        with open(ref_sol, encoding="utf-8") as f:
            text = f.read()
        dst = os.path.join(pdir, "solution.cpp")
        write_text(dst, mask(text))
        made.append(os.path.relpath(dst, ROOT))
    for m in made:
        print("generated", m)


def load_order():
    with open(os.path.join(ROOT, "data", "order.json"), encoding="utf-8") as f:
        return json.load(f)


def day_dirs(n):
    return [os.path.join(ROOT, "problems", it["dir"])
            for it in load_order() if it["day"] == n]


def all_dirs():
    return [os.path.join(ROOT, "problems", it["dir"]) for it in load_order()]


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return
    if sys.argv[1] == "day":
        targets = day_dirs(int(sys.argv[2]))
    elif sys.argv[1] == "all":
        targets = all_dirs()
    else:
        targets = []
        for pattern in sys.argv[1:]:
            targets.extend(sorted(glob.glob(pattern)))
    for t in targets:
        gen_problem(t)


if __name__ == "__main__":
    main()
