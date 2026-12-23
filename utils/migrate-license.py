#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR LicenseRef-CISST
"""Preview or apply mechanical SAW dual-license header and manifest changes.

Run only after confirming that the project-authored files may be dual-licensed.
Review the diff, exclude imported files with --exclude, and add or verify the
repository's LICENSE, LICENSE-CISST, README and third-party notices separately.
JSON schemas and non-source assets also require manual review.
"""

import argparse
import difflib
import fnmatch
import re
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path


SPDX = "SPDX-License-Identifier: MIT OR LicenseRef-CISST"
SOURCE_EXTENSIONS = {".c", ".cc", ".cpp", ".cxx", ".h", ".hpp", ".hxx", ".cdg"}
HASH_EXTENSIONS = {".py", ".cmake", ".sh"}
MODEL_LINE = re.compile(r"(?m)^(?:/\*|//|#).*?(?:-\*-.*?-\*-|ex:\s*set\b).*?\n")
LEGACY = re.compile(
    r"(?m)^(?:#\s*)?--- begin cisst license - do not edit ---\s*\n"
    r"(?:(?:#\s*)?\n)?"
    r"(?:#\s*)?This software is provided \"as is\" under an open source license, with\s*\n"
    r"(?:#\s*)?no warranty\.\s+The complete license can be found in license\.txt and\s*\n"
    r"(?:#\s*)?http://www\.cisst\.org/cisst/license\.txt\.\s*\n"
    r"(?:(?:#\s*)?\n)?"
    r"(?:#\s*)?--- end cisst license ---[ \t]*\n"
)


def migrate_source(text, prefix):
    identifiers = re.findall(r"SPDX-License-Identifier:[^\r\n*]+", text)
    if identifiers:
        if any(identifier.strip() != SPDX for identifier in identifiers):
            raise ValueError("different SPDX identifier; review manually")
        return text
    if "begin cisst license" in text:
        text, count = LEGACY.subn("", text)
        if count != 1:
            raise ValueError("unrecognized cisst license notice; review manually")
    elif re.search(r"(?i)\b(?:copyright|license)\b", text[:2000]):
        raise ValueError("existing copyright or license notice; review manually")
    text = MODEL_LINE.sub("", text)
    # Keep the shebang and Python encoding declaration in their required positions.
    lines = text.splitlines(keepends=True)
    index = 1 if lines and lines[0].startswith("#!") else 0
    for line_index in range(index, min(2, len(lines))):
        if re.match(r"^[ \t]*#.*coding[:=]\s*[-\w.]+", lines[line_index]):
            index = line_index + 1
            break
    lines.insert(index, f"{prefix} {SPDX}\n")
    return "".join(lines)


def migrate_manifest(text):
    root = ET.fromstring(text)
    if root.tag != "package":
        raise ValueError("not a ROS package manifest")
    licenses = [item.text.strip() for item in root.findall("license") if item.text]
    if "cisst" not in licenses:
        if "MIT" in licenses and "LicenseRef-CISST" in licenses:
            return text
        raise ValueError("no cisst license tag; review manually")
    if licenses.count("cisst") != 1:
        raise ValueError("multiple cisst license tags; review manually")
    replacement = []
    for license_name in ("MIT", "LicenseRef-CISST"):
        if license_name not in licenses:
            replacement.append(f"<license>{license_name}</license>")
    pattern = re.compile(r"(?m)^([ \t]*)<license>\s*cisst\s*</license>[ \t]*(\r?\n)")
    updated, count = pattern.subn(
        lambda match: "".join(
            match.group(1) + entry + match.group(2) for entry in replacement
        ),
        text,
    )
    if count != 1:
        raise ValueError("cannot safely replace cisst license tag; review manually")
    ET.fromstring(updated)
    return updated


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("repository", type=Path, help="repository root")
    parser.add_argument("--apply", action="store_true", help="write changes (default: preview)")
    parser.add_argument("--exclude", action="append", default=[], metavar="GLOB",
                        help="exclude a tracked path; repeat for imported code")
    args = parser.parse_args()
    root = args.repository.resolve()
    top = subprocess.check_output(
        ["git", "-C", str(root), "rev-parse", "--show-toplevel"], text=True
    ).strip()
    if root != Path(top).resolve():
        parser.error("repository must be the Git repository root")
    listing = subprocess.check_output(["git", "-C", str(root), "ls-files", "-s", "-z"])
    problems = []
    changes = []
    for entry in listing.split(b"\0"):
        if not entry:
            continue
        metadata, raw_path = entry.split(b"\t", 1)
        mode = metadata.split()[0]
        if mode not in (b"100644", b"100755"):
            continue
        name = raw_path.decode("utf-8", errors="surrogateescape")
        if any(fnmatch.fnmatchcase(name, pattern) for pattern in args.exclude):
            continue
        path = root / name
        if path.is_symlink() or not path.is_file():
            problems.append(f"{name}: missing file or symlink; review manually")
            continue
        if path.name != "package.xml" and path.name != "CMakeLists.txt" and path.suffix not in SOURCE_EXTENSIONS | HASH_EXTENSIONS:
            continue
        try:
            original = path.read_bytes().decode("utf-8")
            if "\r" in original.replace("\r\n", "") or (
                "\r\n" in original and "\n" in original.replace("\r\n", "")
            ):
                raise ValueError("mixed or unsupported line endings; review manually")
            newline = "\r\n" if "\r\n" in original else "\n"
            normalized = original.replace("\r\n", "\n")
            if path.name == "package.xml":
                updated = migrate_manifest(normalized)
            else:
                prefix = "//" if path.suffix in SOURCE_EXTENSIONS else "#"
                updated = migrate_source(normalized, prefix)
            updated = updated.replace("\n", newline)
            if updated != original:
                changes.append((path, original, updated))
        except (UnicodeError, ValueError, ET.ParseError) as error:
            problems.append(f"{name}: {error}")
    if problems:
        for problem in problems:
            print(problem, file=sys.stderr)
        print("No files written; resolve or explicitly exclude these paths.", file=sys.stderr)
        return 1
    for path, original, updated in changes:
        if args.apply:
            path.write_bytes(updated.encode("utf-8"))
            print(path.relative_to(root))
        else:
            sys.stdout.writelines(difflib.unified_diff(
                original.splitlines(keepends=True), updated.splitlines(keepends=True),
                fromfile=str(path), tofile=str(path),
            ))
    print(f"{len(changes)} file(s) {'updated' if args.apply else 'would change'}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
