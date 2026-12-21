#!/usr/bin/env python3
"""Download Advent of Code inputs for a given year using only the stdlib."""

import getpass
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

BASE_URL = "https://adventofcode.com/{year}/day/{day}/input"
REQUEST_DELAY_SECONDS = 0.5
USER_AGENT = "advent_of_code_input_fetcher (personal local script)"


def fetch_day_input(year: int, day: int, session: str) -> str:
    url = BASE_URL.format(year=year, day=day)
    request = urllib.request.Request(
        url,
        headers={
            "Cookie": f"session={session}",
            "User-Agent": USER_AGENT,
        },
    )
    with urllib.request.urlopen(request, timeout=15) as response:
        return response.read().decode("utf-8")


def main() -> int:
    session = getpass.getpass("Enter your AoC session cookie: ").strip()
    if not session:
        print("Error: session cookie cannot be empty.", file=sys.stderr)
        return 1

    year_raw = input("Enter the year: ").strip()
    if not year_raw.isdigit() or len(year_raw) != 4:
        print("Error: please enter a valid 4-digit year.", file=sys.stderr)
        return 1

    year = int(year_raw)
    if year < 2015:
        print("Error: Advent of Code started in 2015.", file=sys.stderr)
        return 1

    output_dir = Path(__file__).resolve().parent / str(year) / "inputs"
    output_dir.mkdir(parents=True, exist_ok=True)

    max_days = 12 if year >= 2025 else 25
    downloaded = 0
    skipped = 0

    for day in range(1, max_days + 1):
        out_path = output_dir / f"day{day:02d}.txt"
        if out_path.exists():
            print(f"Day {day:02d}: already exists, skipping.")
            skipped += 1
            continue

        if downloaded > 0:
            time.sleep(REQUEST_DELAY_SECONDS)

        try:
            data = fetch_day_input(year, day, session)
        except urllib.error.HTTPError as err:
            if err.code == 404:
                print(f"Day {day:02d}: not available yet (HTTP 404). Stopping.")
                break
            if err.code in (400, 401):
                print(
                    f"Day {day:02d}: unauthorized (HTTP {err.code}). "
                    "Check your session cookie.",
                    file=sys.stderr,
                )
                return 1
            print(
                f"Day {day:02d}: failed with HTTP {err.code}. Stopping.",
                file=sys.stderr,
            )
            return 1
        except urllib.error.URLError as err:
            print(
                f"Day {day:02d}: network error ({err.reason}). Stopping.",
                file=sys.stderr,
            )
            return 1

        out_path.write_text(data, encoding="utf-8")
        downloaded += 1
        print(f"Day {day:02d}: saved to {out_path.relative_to(Path(__file__).resolve().parent)}")

    print(f"Done. Downloaded: {downloaded}, skipped: {skipped}.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
