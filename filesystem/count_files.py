"""count regular file entries and their logical byte sizes on linuxx"""
import argparse
import os
import stat
from pathlib import Path


def raise_error(error):
    raise error


def count_files(root):
    files = 0
    total = 0
    if not stat.S_ISDIR(root.lstat().st_mode):
        raise ValueError(f"expected a directory: {root}")
    for directory, _, names in os.walk(root, onerror=raise_error, followlinks=False):
        for name in names:
            info = (Path(directory) / name).lstat()
            if stat.S_ISREG(info.st_mode):
                files += 1
                total += info.st_size
    return files, total


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    args = parser.parse_args()
    try:
        files, total = count_files(args.directory)
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(f"Regular files: {files}\nTotal bytes: {total}")
