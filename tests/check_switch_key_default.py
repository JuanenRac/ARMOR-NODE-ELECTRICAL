#!/usr/bin/env python3
# ARMOR-NODE-ELECTRICAL - the switching image asks for the command key by default: reads main/Kconfig.projbuild (nothing is compiled) and fails when ARMOR_SWITCH_REQUIRE_KEY
# is not on by default, or when a defaults file of the image turns it off.
# Copyright (C) 2026 JuanenRac (Electro Hobby 3D) <electrohobby3d@gmail.com>. GPL-3.0-or-later.
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> int:
    problems: list[str] = []
    text = (ROOT / "main" / "Kconfig.projbuild").read_text(encoding="utf-8")
    match = re.search(r"^config ARMOR_SWITCH_REQUIRE_KEY\r?\n(.*?)(?=^config |\Z)", text, re.S | re.M)
    if match is None:
        problems.append("main/Kconfig.projbuild: the option ARMOR_SWITCH_REQUIRE_KEY is missing")
    else:
        defaults = re.findall(r"^\s+default\s+(\S+)", match.group(1), re.M)
        if defaults != ["y"]:
            problems.append(f"main/Kconfig.projbuild: ARMOR_SWITCH_REQUIRE_KEY must default to y, found {defaults}")
    for name in ("sdkconfig.switching", "sdkconfig.defaults"):
        path = ROOT / name
        if path.is_file() and re.search(r"^(CONFIG_ARMOR_SWITCH_REQUIRE_KEY=n|# CONFIG_ARMOR_SWITCH_REQUIRE_KEY is not set)", path.read_text(encoding="utf-8"), re.M):
            problems.append(f"{name}: turns ARMOR_SWITCH_REQUIRE_KEY off")
    for problem in problems:
        print("FAIL", problem)
    print(f"switch key default, {len(problems)} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
