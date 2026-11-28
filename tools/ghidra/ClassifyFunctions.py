# Classify Ghidra functions into game / library / unknown / thunk.
# @category Greenwood
# @runtime PyGhidra
#
# Output: addr<TAB>size<TAB>class<TAB>name
#
# The classification *policy* lives in tools/classify_functions.py, which is the
# committed, reproducible regeneration path for symbols/functions-classified.tsv
# (it reads symbols/functions.txt + original/Game.exe and needs no Ghidra). This
# Ghidra pass delegates to that policy so both stay identical, and additionally
# reports Ghidra-native thunk mismatches with --audit-thunks.

import hashlib
import os
import sys

_repo = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(_repo, "tools"))
import classify_functions as policy  # noqa: E402

program = currentProgram
fm = program.getFunctionManager()
image = policy.read_binary()
if str(program.getExecutableSHA256()).lower() != hashlib.sha256(image).hexdigest():
    raise RuntimeError("ClassifyFunctions requires the original Windows Game.exe")

args = list(getScriptArgs())
if args not in ([], ["--audit-thunks"]):
    raise RuntimeError("Expected --audit-thunks or no arguments")

native_mismatches = 0
rows = []
native_thunks = set()
for func in fm.getFunctions(True):
    body = func.getBody()
    size = body.getNumAddresses() if body else 0
    name = func.getName()
    addr = func.getEntryPoint().getOffset()
    cls = policy.classify(addr, size, name, image)
    rows.append((addr, size, cls, name))
    if func.isThunk():
        native_thunks.add(addr)
present = {row[0] for row in rows}
rows.extend(
    (addr, size, "UNKNOWN", name)
    for addr, size, name in policy.MAP_GAPS
    if addr not in present
)
table = policy.windows_inventory(rows, image)
if args:
    for line in table.splitlines():
        address, _, cls, name = line.split("\t")
        if int(address, 16) in native_thunks and cls != "THUNK":
            native_mismatches += 1
            print("NATIVE_THUNK_CLASS\t%s\t%s\t%s" % (address, cls, name))
    print("# native thunk classification mismatches=%d" % native_mismatches)
else:
    print(table.rstrip("\n"))
