"""Compare the three Unreleased tabs, or apply and verify their source updates."""

import argparse
import subprocess
import sys


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--apply", action="store_true", help="write changes before checking")
    args = parser.parse_args()
    stale = False
    for section in ("item_acquisition", "encounters", "moves"):
        command = [sys.executable, "-m", f"tools.elastic_emerald_helpers.update_{section}_spreadsheet"]
        if args.apply:
            subprocess.run(command, check=True)
        result = subprocess.run([*command, "--check"])
        stale |= result.returncode != 0
    raise SystemExit(int(stale))


if __name__ == "__main__":
    main()
