#!/usr/bin/env python3
"""Black-box acceptance tests for ast-one."""

from __future__ import annotations

import argparse
import json
import pathlib
import subprocess
import sys
import tempfile


ROOT = pathlib.Path(__file__).resolve().parent
FIXTURES = ROOT / "fixtures"


def run(binary: pathlib.Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [str(binary), *map(str, args)],
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
    )


def parse_json(result: subprocess.CompletedProcess[str]) -> dict:
    try:
        return json.loads(result.stdout)
    except json.JSONDecodeError as exc:
        raise AssertionError(
            f"expected JSON stdout; got {result.stdout!r}; stderr={result.stderr!r}"
        ) from exc


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def test_valid_c(binary: pathlib.Path) -> None:
    source = FIXTURES / "valid_c.c"
    result = run(binary, source, "--", "-x", "c", "-std=c17")
    data = parse_json(result)
    require(result.returncode == 0, f"C fixture failed: {result.stderr}")
    require(data["status"] == "success", "C fixture status is not success")
    require(data["language"] == "c", "C language was not detected")
    names = {decl["name"] for decl in data["ast"]["declarations"]}
    require("main" in names and "calculate" in names, "C functions missing from AST")
    require(data["ast"]["counts"]["structs"] >= 1, "C struct missing from AST")
    main = next(d for d in data["ast"]["declarations"] if d["name"] == "main")
    loc = main["location"]
    require(loc["line"] == 11 and loc["column"] > 0, "C source location is incorrect")
    require(loc["file"].endswith("valid_c.c"), "C filename mapping is incorrect")


def test_valid_cpp(binary: pathlib.Path) -> None:
    source = FIXTURES / "valid_cpp.cpp"
    result = run(binary, source, "--", "-x", "c++", "-std=c++20")
    data = parse_json(result)
    require(result.returncode == 0, f"C++ fixture failed: {result.stderr}")
    require(data["status"] == "success", "C++ fixture status is not success")
    require(data["language"] == "c++", "C++ language was not detected")
    names = {decl["name"] for decl in data["ast"]["declarations"]}
    require("example::Calculator" in names, "C++ class missing from AST")
    require("example::Point" in names, "C++ struct missing from AST")
    require("example::Mode" in names, "C++ enum missing from AST")
    require(data["ast"]["counts"]["namespaces"] >= 1, "namespace missing from AST")


def test_missing_and_present_include(binary: pathlib.Path) -> None:
    source = FIXTURES / "missing_include.c"
    missing = run(binary, source, "--", "-x", "c", "-std=c17")
    missing_data = parse_json(missing)
    require(missing.returncode == 1, "missing include should return exit code 1")
    require(missing_data["status"] in {"partial", "error"}, "missing include status unexpected")
    messages = "\n".join(d["message"] for d in missing_data["diagnostics"])
    require("fixture.h" in messages, "missing-header diagnostic was not captured")

    include_dir = FIXTURES / "include"
    present = run(binary, source, "--", "-x", "c", "-std=c17", f"-I{include_dir}")
    present_data = parse_json(present)
    require(present.returncode == 0, f"include path did not fix parse: {present.stderr}")
    require(present_data["status"] == "success", "include fixture status is not success")


def test_invalid_source(binary: pathlib.Path) -> None:
    source = FIXTURES / "invalid_syntax.cpp"
    result = run(binary, source, "--", "-x", "c++", "-std=c++20")
    data = parse_json(result)
    require(result.returncode == 1, "invalid source should return exit code 1")
    require(data["status"] in {"partial", "error"}, "invalid source status unexpected")
    require(any(d["severity"] in {"error", "fatal"} for d in data["diagnostics"]),
            "invalid source produced no compiler error diagnostic")


def test_nonexistent_source(binary: pathlib.Path) -> None:
    result = run(binary, FIXTURES / "does-not-exist.c", "--", "-x", "c")
    require(result.returncode == 2, "nonexistent file should return exit code 2")
    require("does not exist" in result.stderr, "missing-file error was not explained")


def test_compilation_database(binary: pathlib.Path) -> None:
    source = (FIXTURES / "valid_cpp.cpp").resolve()
    with tempfile.TemporaryDirectory(prefix="ast-one-db-") as directory:
        build = pathlib.Path(directory)
        database = [{
            "directory": str(source.parent),
            "arguments": [
                "clang++", "-x", "c++", "-std=c++20", "-c", str(source)
            ],
            "file": str(source),
        }]
        (build / "compile_commands.json").write_text(
            json.dumps(database), encoding="utf-8"
        )
        result = run(binary, "-p", build, source)
        data = parse_json(result)
        require(result.returncode == 0, f"compilation database mode failed: {result.stderr}")
        require(data["status"] == "success", "database mode status is not success")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", required=True, type=pathlib.Path)
    args = parser.parse_args()
    binary = args.binary.resolve()
    if not binary.is_file():
        print(f"test error: binary not found: {binary}", file=sys.stderr)
        return 2

    tests = [
        test_valid_c,
        test_valid_cpp,
        test_missing_and_present_include,
        test_invalid_source,
        test_nonexistent_source,
        test_compilation_database,
    ]
    failures = []
    for test in tests:
        try:
            test(binary)
            print(f"PASS {test.__name__}")
        except Exception as exc:  # print all failures in one run
            failures.append((test.__name__, str(exc)))
            print(f"FAIL {test.__name__}: {exc}", file=sys.stderr)

    if failures:
        print(f"{len(failures)} test(s) failed", file=sys.stderr)
        return 1
    print(f"{len(tests)} tests passed")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
