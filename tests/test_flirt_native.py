"""Qualified hosts keep the published python-flirt native module.

PEP 508 markers cannot tell musl or free-threaded CPython from the normal
builds, so a matching platform is not acceptance. The running interpreter's
SOABI has to be one of the four qualified tags before the module hash counts.
"""

from __future__ import annotations

import hashlib
import platform
import sys
import sysconfig
from importlib.metadata import distribution
from pathlib import Path

import pytest

QUALIFIED_MODULES = {
    "cpython-315-x86_64-linux-gnu": (
        "flirt/flirt.cpython-315-x86_64-linux-gnu.so",
        "4bca0775a106b1e7ff0ed162ddcbe69872f0261ca90d942b73cbe59093f1467c",
    ),
    "cpython-315-aarch64-linux-gnu": (
        "flirt/flirt.cpython-315-aarch64-linux-gnu.so",
        "bd1513b80e2edc1a4dad3ab1e763d611ad5a302d1cf7fe3be99882e4fd680c83",
    ),
    "cpython-315-darwin": (
        "flirt/flirt.cpython-315-darwin.so",
        "ee3613fffb94d4366bb1124915ca8c81fbdabbc1fb5656003cabaf801fb32cd9",
    ),
    "cp315-win_amd64": (
        "flirt/flirt.cp315-win_amd64.pyd",
        "9a6591505745c72800fd41f332f652cfead413dee869b213b7ae98fb4d82724a",
    ),
}

_PLATFORM_LOOKALIKES = {
    ("linux", "x86_64"),
    ("linux", "aarch64"),
    ("darwin", "arm64"),
    ("win32", "AMD64"),
}


def test_qualified_flirt_module_hash() -> None:
    soabi = sysconfig.get_config_var("SOABI") or ""
    expected = QUALIFIED_MODULES.get(soabi)
    if expected is None:
        machine = platform.machine()
        if sys.platform == "win32" and machine.lower() == "amd64":
            machine = "AMD64"
        if sys.version_info[:2] == (3, 15) and (sys.platform, machine) in _PLATFORM_LOOKALIKES:
            pytest.fail(
                f"SOABI {soabi or '(missing)'} is not a qualified normal-GIL module; "
                "keep Rebrew's published source archive"
            )
        pytest.skip(
            "this interpreter has no qualified python-flirt wheel; "
            "Rebrew's published source archive remains the requirement"
        )
    relative, digest = expected
    files = distribution("python-flirt").files
    assert files is not None
    matches = [entry for entry in files if entry.as_posix().endswith(relative)]
    assert [entry.as_posix() for entry in matches] == [relative]
    found = hashlib.sha256(Path(matches[0].locate()).read_bytes()).hexdigest()
    assert found == digest


def test_flirt_lookalike_soabi_would_fail_not_skip(monkeypatch: pytest.MonkeyPatch) -> None:
    # Bug let through: a musl/free-threaded CPython 3.15 on linux/x86_64
    # (SOABI cpython-315-x86_64-linux-musl or -315t-) has no qualified
    # wheel yet matches a PEP 508 marker. The test above reaches
    # pytest.fail only on the running interpreter, so on the qualified
    # host CI always runs, weakening that fail to a skip kept every
    # test green while the lookalike host silently accepted the wheel.
    # Drive the real test body under a fake SOABI/platform: must fail.
    monkeypatch.setattr(sysconfig, "get_config_var", lambda _name: "cpython-315-x86_64-linux-musl")
    monkeypatch.setattr(sys, "platform", "linux")
    monkeypatch.setattr(platform, "machine", lambda: "x86_64")
    monkeypatch.setattr(sys, "version_info", (3, 15, 0, "final", 0))
    with pytest.raises(pytest.fail.Exception, match="not a qualified"):
        test_qualified_flirt_module_hash()
    # 3.15 on a non-lookalike platform with no qualified wheel skips
    # (source archive is the requirement), never fails.
    monkeypatch.setattr(platform, "machine", lambda: "ppc64le")
    with pytest.raises(pytest.skip.Exception):  # type: ignore[attr-defined]
        test_qualified_flirt_module_hash()
    # Non-3.15 lookalike platform also skips.
    monkeypatch.setattr(platform, "machine", lambda: "x86_64")
    monkeypatch.setattr(sys, "version_info", (3, 14, 0, "final", 0))
    with pytest.raises(pytest.skip.Exception):  # type: ignore[attr-defined]
        test_qualified_flirt_module_hash()
