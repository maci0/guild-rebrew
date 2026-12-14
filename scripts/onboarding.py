"""Prepare and check the native onboarding inputs for a Guild edition."""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

EDITIONS = {
    "goldtl": (
        "Europa1400Gold_TL.exe",
        "0x0041FA00",
        "6fe7a24c93192f6511bc8595eb82fd166db44f6cbeaf7c2f036838f3b4af45",
    ),
    "gold": (
        "Europa1400Gold.exe",
        "0x004076B0",
        "7d1f178f6463ab41f90987451187a93056814293832a5d2c76444dbd087e3ae8",
    ),
    "server": (
        "server.dll",
        "0x10001000",
        "3cc2ce9049e41ab6d0eea042df4966fbf57e5e27c67fb923e81709d2683609d1",
    ),
    "goldde": (
        "GildeGold_TL.exe",
        "0x00419250",
        "cd40c06ee82db8e240a32d50f24481dfa980594a6faebd5c55989ef08cb2f6d0",
    ),
    "serverde": (
        "server_de.dll",
        "0x10008CB0",
        "b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06",
    ),
}


def command(*args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(args, capture_output=True, text=True, check=False)  # noqa: S603


def rebrew(*args: str) -> subprocess.CompletedProcess[str]:
    return command(sys.executable, "-m", "rebrew.app.main", *args)


def smoke(target: str, address: str, profile: str) -> bool:
    image = rebrew("toolchain", "status", profile, "--json")
    if image.returncode:
        print(image.stderr, file=sys.stderr, end="")
        return False
    payload = json.loads(image.stdout)
    print(f"{profile} image: {payload.get('image_id') or payload['image']}", flush=True)
    result = rebrew("test", address, "--target", target, "--no-promote", "--json")
    if result.stdout:
        print(result.stdout, end="")
    if result.returncode:
        print(result.stderr, file=sys.stderr, end="")
        return False
    return json.loads(result.stdout)["status"] in {"EXACT", "RELOC"}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("import", "doctor", "smoke", "check"))
    parser.add_argument("edition", choices=(*EDITIONS, "all"))
    args = parser.parse_args()
    if args.action == "smoke" and args.edition == "all":
        parser.error("smoke requires one edition")
    with Path("rebrew-project.toml").open("rb") as stream:
        targets = tomllib.load(stream)["targets"]
    editions = EDITIONS if args.edition == "all" else (args.edition,)
    profiles = {targets[EDITIONS[edition][0]]["compiler"]["profile"] for edition in editions}
    if {"server", "serverde"}.intersection(editions):
        profiles.add("msvc-6.0-sp5-crt")
    pins = dict(line.split() for line in Path("toolchain-images.lock").read_text().splitlines())
    selected = {profile: image for profile, image in pins.items() if profile in profiles}
    if profiles.difference(selected):
        parser.error(f"missing image pins: {', '.join(sorted(profiles.difference(selected)))}")
    if args.action in {"import", "check"}:
        if args.action == "check" and Path(os.environ.get("XDG_CACHE_HOME", "")).exists():
            parser.error("check requires XDG_CACHE_HOME to name a fresh directory")
        for profile, image in selected.items():
            for cached in ((False, True) if args.action == "check" else (False,)):
                result = rebrew("toolchain", "pull", profile, "--registry-image", image, "--json")
                if result.returncode:
                    print(result.stderr, file=sys.stderr, end="")
                    print("Check package access and run crane auth login; see docs/build.md.")
                    return 1
                present = json.loads(result.stdout)["already_present"]
                if args.action == "check" and present != cached:
                    print(f"{profile}: unexpected cache state {present}", file=sys.stderr)
                    return 1
                print(f"{profile}: {'cached' if present else 'imported'}", flush=True)
        if args.action == "import":
            return 0

    problems = []
    if args.action != "smoke":
        tools = (
            "crane",
            "unshare",
            "cmake",
            "pkg-config",
            "llvm-ar",
            "llvm-mc",
            "7z",
            "cabextract",
            "wine",
            "i686-w64-mingw32-gcc",
        )
        problems.extend(
            f"Install {tool}; see docs/build.md#prerequisites."
            for tool in tools
            if shutil.which(tool) is None
        )
        if shutil.which("pkg-config") and command("pkg-config", "--exists", "json-c").returncode:
            problems.append("Install the json-c development package.")
        if (
            shutil.which("unshare")
            and command("unshare", "--user", "--map-root-user", "true").returncode
        ):
            problems.append("Enable unprivileged user namespaces; see docs/build.md#prerequisites.")
        for profile, image in selected.items():
            status = rebrew("toolchain", "status", profile, "--json")
            payload = None if status.returncode else json.loads(status.stdout)
            actual = None if payload is None else payload.get("image_id")
            # Pinned rebrew no longer returns a digest; image_pulled + image
            # name is the available signal. Digest equality stays for any
            # future image_id field.
            if actual == image.partition("@")[2] or (
                actual is None and payload is not None and payload.get("image_pulled")
            ):
                continue
            if actual is not None:
                problems.append(
                    f"{profile} resolves to {actual}. Disable the local container daemon "
                    "and run make setup-toolchains to use the pinned image."
                )
            elif not shutil.which("crane") or command("crane", "digest", image).returncode:
                problems.append(
                    f"Check GHCR access for {profile}. See docs/build.md#prepare-compiler-images."
                )
            else:
                problems.append(
                    f"Import {profile} with make setup-toolchains EDITION={args.edition}."
                )

    for edition in editions:
        target, _, digest = EDITIONS[edition]
        path = Path(targets[target]["binary"])
        try:
            with path.open("rb") as stream:
                actual = hashlib.file_digest(stream, "sha256").hexdigest()
            if actual != digest:
                problems.append(f"{path} has the wrong SHA-256; expected {digest}.")
        except OSError as exc:
            problems.append(f"{path}: {exc.strerror}. See docs/build.md#reference-inputs.")
    if problems:
        print("\n".join(problems), file=sys.stderr)
        return 1
    passed = True
    for edition in editions:
        target, address, _ = EDITIONS[edition]
        passed = smoke(target, address, targets[target]["compiler"]["profile"]) and passed
    return 0 if passed else 1


if __name__ == "__main__":
    sys.exit(main())
