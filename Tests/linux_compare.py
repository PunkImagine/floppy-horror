"""Compare Windows and Linux hidden-probe outputs byte for byte.

Usage: python -B Tests/linux_compare.py WINDOWS_DIR LINUX_DIR

Every file below the two run directories is compared except the two files
whose contents are runtime measurements by design: timing.bin and stats.bin.
The script prints the count of compared files and a SHA-256 for each file.
"""
import hashlib
import sys
from pathlib import Path

MEASUREMENTS = {"timing.bin", "stats.bin"}


def manifest(root):
    files = {}
    for path in sorted(root.rglob("*")):
        if path.is_file() and path.name not in MEASUREMENTS:
            files[path.relative_to(root).as_posix()] = hashlib.sha256(
                path.read_bytes()).hexdigest()
    return files


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: linux_compare.py WINDOWS_DIR LINUX_DIR")
    windows = Path(sys.argv[1])
    linux = Path(sys.argv[2])
    if not windows.is_dir() or not linux.is_dir():
        raise SystemExit("both arguments must be directories")
    a = manifest(windows)
    b = manifest(linux)
    names = sorted(set(a) | set(b))
    ok = True
    for name in names:
        left = a.get(name, "<missing>")
        right = b.get(name, "<missing>")
        same = left == right
        ok &= same
        print(f"{'OK' if same else 'DIFF'}  {name}  {left}  {right}")
    different = [n for n in names if a.get(n) != b.get(n)]
    print(f"Compared {len(names)} files; {len(different)} differences")
    print("Windows manifest:", hashlib.sha256(
        "\n".join(f"{n} {a.get(n, '')}" for n in names).encode()).hexdigest())
    print("Linux manifest:  ", hashlib.sha256(
        "\n".join(f"{n} {b.get(n, '')}" for n in names).encode()).hexdigest())
    if not ok:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
