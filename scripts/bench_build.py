#!/usr/bin/env python3
"""Compare Make and Ninja build times for the generated build graph."""

from __future__ import annotations

import argparse
import os
import statistics
import subprocess
import sys
import time
from pathlib import Path
from typing import Final, cast

ROOT: Final = Path(__file__).resolve().parent.parent
TOUCH: Final[str] = "test/unit/string/jstr_strnchr/jstr_strnchr.c"
CASE_CHOICES: Final[list[str]] = ["full", "noop", "incr", "all"]
SYSTEM_CHOICES: Final[list[str]] = ["make", "ninja", "both"]


class CliArgs:
    def __init__(self, values: dict[str, object]) -> None:
        self.values = values

    @classmethod
    def from_namespace(cls, ns: argparse.Namespace) -> CliArgs:
        return cls(cast(dict[str, object], vars(ns)))

    def string(self, key: str) -> str:
        value = self.values[key]
        if not isinstance(value, str):
            raise TypeError("expected string for %s" % key)
        return value

    def integer(self, key: str) -> int:
        value = self.values[key]
        if type(value) is not int:
            raise TypeError("expected integer for %s" % key)
        return value

    def boolean(self, key: str) -> bool:
        value = self.values[key]
        if type(value) is not bool:
            raise TypeError("expected boolean for %s" % key)
        return value


def jobs_default() -> str:
    try:
        return str(len(os.sched_getaffinity(0)))
    except AttributeError:
        return str(os.cpu_count() or 1)


def build_env(with_ccache: bool) -> dict[str, str]:
    env = dict(os.environ)
    if not with_ccache:
        env["CCACHE"] = ""
    return env


def run(cmd: list[str], env: dict[str, str]) -> tuple[int, float]:
    t = time.perf_counter()
    proc = subprocess.run(
        cmd,
        cwd=ROOT,
        env=env,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )
    return proc.returncode, time.perf_counter() - t


def clean() -> int:
    return run([sys.executable, str(ROOT / "build.py"), "clean"], dict(os.environ))[0]


def gen_ninja(env: dict[str, str]) -> tuple[int, float]:
    return run([sys.executable, str(ROOT / "build.py"), "generate"], env)


def build_cmd(system: str, jobs: str) -> list[str]:
    if system == "make":
        return ["make", "-f", "Makefile.legacy", "-j%s" % jobs, "testbuild"]
    return [sys.executable, str(ROOT / "build.py"), "build", "-j%s" % jobs, "testbuild"]


def full(system: str, env: dict[str, str], jobs: str) -> tuple[float, float]:
    clean()
    gen = 0.0
    if system != "make":
        rc, gen = gen_ninja(env)
        if rc != 0:
            sys.exit("bench-build: generate failed")
    rc, dt = run(build_cmd(system, jobs), env)
    if rc != 0:
        sys.exit("bench-build: %s build failed" % system)
    return gen, dt


def noop(
    system: str,
    env: dict[str, str],
    jobs: str,
    runs: int,
) -> list[float]:
    times: list[float] = []
    for _ in range(runs):
        rc, dt = run(build_cmd(system, jobs), env)
        if rc != 0:
            sys.exit("bench-build: %s no-op build failed" % system)
        times.append(dt)
    return times


def incr(
    system: str,
    env: dict[str, str],
    jobs: str,
    runs: int,
) -> list[float]:
    times: list[float] = []
    for _ in range(runs):
        os.utime(ROOT / TOUCH, None)
        rc, dt = run(build_cmd(system, jobs), env)
        if rc != 0:
            sys.exit("bench-build: %s incremental build failed" % system)
        times.append(dt)
    return times


def fmt(values: list[float]) -> str:
    return ", ".join("%.3f" % v for v in values)


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--case", choices=CASE_CHOICES, default="all")
    ap.add_argument("--system", choices=SYSTEM_CHOICES, default="both")
    ap.add_argument("--runs", type=int, default=3)
    ap.add_argument("--jobs", default=jobs_default())
    ap.add_argument("--with-ccache", action="store_true")
    args = CliArgs.from_namespace(ap.parse_args())

    with_ccache = args.boolean("with_ccache")
    case = args.string("case")
    system_arg = args.string("system")
    jobs = args.string("jobs")
    runs = args.integer("runs")
    env = build_env(with_ccache)
    systems: list[str] = ["make", "ninja"] if system_arg == "both" else [system_arg]

    print(
        "bench-build: jobs=%s ccache=%s case=%s systems=%s"
        % (jobs, "on" if with_ccache else "off", case, ",".join(systems))
    )
    if case in ("full", "all"):
        print("bench-build: WARNING: this deletes build/")

    results: dict[str, dict[str, float]] = {}
    for system in systems:
        print("== %s ==" % system, flush=True)
        row: dict[str, float] = {}
        if case in ("full", "all"):
            gen, full_time = full(system, env, jobs)
            row["gen"] = gen
            row["full"] = full_time
            print(
                "  full: %.2fs%s"
                % (full_time, " (gen %.3fs)" % gen if gen else ""),
                flush=True,
            )
        if case in ("noop", "all"):
            t = noop(system, env, jobs, runs)
            row["noop"] = statistics.median(t)
            print("  no-op [%s]: median %.3fs" % (fmt(t), row["noop"]), flush=True)
        if case in ("incr", "all"):
            t = incr(system, env, jobs, runs)
            row["incr"] = statistics.median(t)
            print("  one-test [%s]: median %.3fs" % (fmt(t), row["incr"]), flush=True)
        results[system] = row

    if len(results) == 2:
        print("\n| case | make | ninja | speedup |")
        print("|---|---:|---:|---:|")
        for key, label in (("full", "full"), ("noop", "no-op"), ("incr", "one test")):
            if key in results["make"] and key in results["ninja"]:
                m = results["make"][key]
                n = results["ninja"][key]
                print(
                    "| %s | %.3fs | %.3fs | %.2fx |"
                    % (label, m, n, m / n if n else 0)
                )


if __name__ == "__main__":
    main()
