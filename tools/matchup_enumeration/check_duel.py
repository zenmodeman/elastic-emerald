"""Elastic-tests: CLI regressions for an already compiled standalone solver."""

import subprocess
import sys
from pathlib import Path


def check(binary, arguments, *expected, invalid=False):
    result = subprocess.run([binary, *arguments.split()], capture_output=True, text=True)
    output = result.stdout + result.stderr
    if result.returncode != int(invalid) or any(token not in output for token in expected):
        raise AssertionError(f"Elastic-tests: {arguments}\nExpected {expected}\n{output}")


if __name__ == "__main__":
    binary = Path(sys.argv[1]).resolve()
    spread = "--item glove --fake-out yes --ev 148 120 240 0"
    check(binary, spread + " --objective stress", "Stats: HP 298, Atk 276, effective Def 356",
          "Foe HP/Atk/Def/Spe 360/261/226/317", "Stress scenario:")
    check(binary, spread + " --profile historical --objective stress",
          "Stats: HP 298, Atk 276, effective Def 356")
    check(binary, "--evless --fake-out yes --objective stress",
          "Foe HP/Atk/Def/Spe 331/226/226/248", "Stats: HP 261, Atk 246")
    check(binary, "--evless --fake-out yes --state 1 1 0 0 0 -1",
          "* Mach Punch: loss 0, worst HP 1", "Drain Punch: loss 1")
    check(binary, "--evless --item shell --fake-out no --state 100 24 0 0 0 -1",
          "Mach Punch: loss 0, worst HP 104")
    check(binary, "--evless --item band --fake-out no --lock mach --objective win",
          "Sequence mass check:", "* Mach Punch:")
    check(binary, spread + " --evless", "conflicts", invalid=True)
    check(binary, "--evless --fake-out yes --state 262 1 0 0 0 -1",
          "invalid state", invalid=True)
