"""Compile the parsed Flipper file into C. Run from any directory."""
from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
records = re.split(r"^#\s*$", (root / "LG_32LF510B.ir").read_text(), flags=re.M)[1:]
entries = []
for record in records:
    fields = dict(line.split(": ", 1) for line in record.strip().splitlines())
    assert fields["type"] == "parsed" and fields["protocol"] == "NEC"
    name = fields["name"]
    assert re.fullmatch(r"[A-Za-z0-9_]+", name)
    addr, command = (int.from_bytes(bytes.fromhex(fields[k]), "little") for k in ("address", "command"))
    entries.append((name, addr, command))
assert len(set(name for name, _, _ in entries)) == len(entries)
out = ["// Generated from LG_32LF510B.ir by tools/commands.py", "#pragma once",
       '#include <infrared.h>', "typedef enum {"]
out += [f"    Cmd{name}," for name, _, _ in entries]
out += ["    CmdCount,", "} Command;", "", "static const InfraredMessage lg_signals[CmdCount] = {"]
out += [f"    [Cmd{name}] = {{.protocol=InfraredProtocolNEC, .address=0x{addr:02X}, .command=0x{cmd:02X}}},"
        for name, addr, cmd in entries]
(root/"generated/commands.h").write_text("\n".join(out + ["};", ""]))
