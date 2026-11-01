#!/usr/bin/env python3
"""Reject email-like values newly added to the staged diff."""

import re
import subprocess
import sys

EMAIL_RE = re.compile(
    r"[A-Za-z0-9.!#$%&'*+/=?^_`{|}~-]+@"
    r"[A-Za-z0-9](?:[A-Za-z0-9-]*[A-Za-z0-9])?"
    r"(?:\.[A-Za-z0-9](?:[A-Za-z0-9-]*[A-Za-z0-9])?)+"
)


def main() -> int:
    result = subprocess.run(
        [
            "git",
            "diff",
            "--cached",
            "--no-ext-diff",
            "--unified=0",
            "--no-color",
            "--",
        ],
        check=False,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    if result.returncode != 0:
        print("Could not inspect staged changes:", file=sys.stderr)
        print(result.stderr, file=sys.stderr, end="")
        return result.returncode

    current_path = "<unknown file>"
    findings: list[str] = []
    for line in result.stdout.splitlines():
        if line.startswith("+++ b/"):
            current_path = line[6:]
        elif line.startswith("+") and not line.startswith("+++"):
            if EMAIL_RE.search(line[1:]):
                findings.append(current_path)

    if findings:
        print(
            "Email-like text was found in added staged lines. "
            "Review it before committing:",
            file=sys.stderr,
        )
        for path in sorted(set(findings)):
            print(f"  {path}", file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
