#!/usr/bin/env python3
"""Source checks of what only runs on the board or in a browser: the live refresh of the relays, the narrow screen, and the random bytes of the switching task."""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
APP = (ROOT / "panel" / "app.js").read_text(encoding="utf-8")
SWITCHING = (ROOT / "main" / "switching.cpp").read_text(encoding="utf-8")
failures = []


def check(condition, message):
    if not condition:
        failures.append(message)


patch = APP[APP.index("function patchLive()"):APP.index("function updatePills()")]
check("relay-actions-" in patch and "relayActions(" in patch, "the live refresh must replace the state and the button of every relay")
check("bus2-live" in patch, "the live refresh must update the second serial line")
check(re.search(r'narrow \? null : el\("div", \{ class: "side-foot" \}', APP) is not None, "a narrow screen must not leave the account in the hidden side foot")
check('narrow ? el("div", { class: "actions account" }, account)' in APP, "a narrow screen must show sign out and language in the header")

command = SWITCHING[SWITCHING.index("void on_command("):SWITCHING.index("void start(")]
check(command.find("random_bytes") != -1 and command.find("random_bytes") < command.find("guard(g_lock)"), "the random bytes must be drawn before g_lock is taken")
check(SWITCHING.count("random_bytes(") == 1, "no other draw of random bytes, which waits for the converter, may happen under the lock of the switching task")

for failure in failures:
    print("FAIL", failure)
print("live and locks:", "OK" if not failures else f"{len(failures)} failure(s)")
sys.exit(1 if failures else 0)
