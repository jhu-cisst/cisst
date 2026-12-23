#!/usr/bin/env python3
"""Apply mechanical cisst 1.x to cisst2 source migrations."""

from __future__ import annotations

import argparse
import difflib
import re
from pathlib import Path


VECTOR_REPLACEMENTS = {
    "vctDoubleVec": "Eigen::VectorXd",
    "vctIntVec": "Eigen::VectorXi",
    "vctUIntVec": "Eigen::Matrix<unsigned int, Eigen::Dynamic, 1>",
    "vctLongVec": "Eigen::Matrix<long, Eigen::Dynamic, 1>",
    "vctUShortVec": "Eigen::Matrix<unsigned short, Eigen::Dynamic, 1>",
    "vctUCharVec": "Eigen::Matrix<unsigned char, Eigen::Dynamic, 1>",
    "vctBoolVec": "Eigen::Array<bool, Eigen::Dynamic, 1>",
}

VECTOR_METHOD_REPLACEMENTS = {
    ".SetSize(": ".resize(",
    ".SetAll(": ".setConstant(",
    ".Any()": ".any()",
    ".All()": ".all()",
}

LOG_PATTERN = re.compile(
    r"(CMN_LOG_(?:CLASS_INIT|CLASS_RUN|RUN)_(VERBOSE|WARNING|ERROR))"
    r"\s*<<\s*(.*?);",
    re.DOTALL,
)


def replace_vectors(source: str) -> str:
    for old, new in {**VECTOR_REPLACEMENTS, **VECTOR_METHOD_REPLACEMENTS}.items():
        source = source.replace(old, new)
    return source


def replace_cmake_components(source: str) -> str:
    for component in (
        "cisstVectorQt",
        "cisstVector",
        "cisstNumerical",
        "cisstNetlib",
    ):
        source = re.sub(rf"(?m)^[ \t]+{re.escape(component)}\s*$", "", source)
    return source


def convert_stream_logs(
    source: str,
    default_logger: str,
    nested_logger: str,
    nested_marker: str,
) -> str:
    def replacement(match: re.Match[str]) -> str:
        level = {
            "VERBOSE": "debug",
            "WARNING": "warn",
            "ERROR": "error",
        }[match.group(2)]
        parts = [part.strip() for part in match.group(3).split("<<")]
        parts = [
            part
            for part in parts
            if part and part not in ("std::endl", "std::flush")
        ]
        logger = default_logger
        if nested_marker:
            marker = source.rfind(nested_marker, 0, match.start())
            method_close = source.rfind("\n}", 0, match.start())
            if marker > method_close:
                logger = nested_logger
        format_string = "{}" * len(parts)
        arguments = ", ".join(parts)
        return f'{logger}->{level}("{format_string}", {arguments});'

    return LOG_PATTERN.sub(replacement, source)


def migrate(source: str, args: argparse.Namespace) -> str:
    if args.cmake:
        source = replace_cmake_components(source)
    if args.vectors:
        source = replace_vectors(source)
    if args.logs:
        source = convert_stream_logs(
            source,
            args.default_logger,
            args.nested_logger,
            args.nested_marker,
        )
    return source


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Apply selected mechanical cisst 1.x to cisst2 migrations."
    )
    parser.add_argument("files", nargs="+", type=Path)
    parser.add_argument("--vectors", action="store_true")
    parser.add_argument("--cmake", action="store_true")
    parser.add_argument("--logs", action="store_true")
    parser.add_argument(
        "--default-logger",
        default="this->Logger()",
        help="logger expression used for normal member methods",
    )
    parser.add_argument(
        "--nested-logger",
        default="mParent->Logger()",
        help="logger expression used inside a nested helper type",
    )
    parser.add_argument(
        "--nested-marker",
        default="",
        help="method signature text identifying calls that use --nested-logger",
    )
    parser.add_argument("--check", action="store_true", help="print diffs without writing")
    args = parser.parse_args()

    for path in args.files:
        original = path.read_text()
        updated = migrate(original, args)
        if updated == original:
            continue
        if args.check:
            print(
                "".join(
                    difflib.unified_diff(
                        original.splitlines(keepends=True),
                        updated.splitlines(keepends=True),
                        fromfile=str(path),
                        tofile=str(path),
                    )
                ),
                end="",
            )
        else:
            path.write_text(updated)
            print(path)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
