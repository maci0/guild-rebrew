"""Refresh README statistics and graphs from the pinned Rebrew environment."""

import json
import subprocess
from collections import Counter
from pathlib import Path

from rebrew.config import load_config
from rebrew.metadata.functions import load_metadata
from rebrew.naming import external_vas, inside_annotated_vas, load_data, scope_to_target
from rebrew.workspace.names import is_placeholder_name


def capture(*args: str) -> str:
    return subprocess.check_output(args, text=True)


def function_names(name: str, total: int) -> Counter[str]:
    cfg = load_config(target=name)
    functions, existing, _ = load_data(cfg)
    libraries = external_vas(existing, cfg.external_libs)
    existing = scope_to_target(existing, cfg)
    inventory = {function.va: function.name for function in functions}
    addresses = (
        set(existing) | (inventory.keys() - inside_annotated_vas(functions, existing))
    ) - libraries
    if len(addresses) != total:
        raise ValueError(f"{name}: naming and function totals disagree")
    metadata = load_metadata(cfg.metadata_dir, deepcopy=False)
    counts: Counter[str] = Counter()
    for va in addresses:
        row = metadata.get((cfg.module, va), {})
        label = row.get("name") or existing.get(va, {}).get("symbol") or inventory.get(va) or ""
        if not label:
            counts["unnamed"] += 1
        elif is_placeholder_name(label):
            counts["generated"] += 1
        else:
            counts["named"] += 1
    return counts


def main() -> None:
    snapshot = capture("rebrew", "status", "--all-targets", "--json")
    targets = json.loads(snapshot)["targets"]
    data_names = json.loads(capture("rebrew", "data", "status", "--all-targets", "--json"))[
        "targets"
    ]
    date = capture(
        "git", "log", "-1", "--format=%cs", "--", "src", "db", "layout", "rebrew-*.toml"
    ).strip()
    lines = [
        f"Snapshot inputs through {date}.",
        "",
        "| Target | C matches | Named functions | Generated | Unnamed | Named data | Generated | Unnamed |",
        "| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |",
    ]
    for name, target in targets.items():
        total = target["functions"]["total"]
        names = function_names(name, total)
        data = data_names[name]
        c_matches = sum(target["status"].get(key, 0) for key in ("EXACT", "RELOC"))
        c_matches -= target["naked_matched"]
        lines.append(
            f"| `{name}` | {c_matches:,} / {total:,} | {names['named']:,} | "
            f"{names['generated']:,} | {names['unnamed']:,} | {data['meaningful']:,} | "
            f"{data['generated']:,} | {data['unnamed']:,} |"
        )

    readme = Path("README.md")
    before, section = readme.read_text().split("<!-- status:start -->\n")
    _, after = section.split("<!-- status:end -->")
    outputs = {
        readme: before
        + "<!-- status:start -->\n"
        + "\n".join(lines)
        + "\n<!-- status:end -->"
        + after
    }
    for mode, filename in (
        ("summary", "reconstruction-status.svg"),
        ("map", "function-map.svg"),
        ("data", "data-verification.svg"),
    ):
        outputs[Path("docs/assets") / filename] = subprocess.run(
            ["rebrew", "coverage", "progress-svg", "--mode", mode, "--date", date],
            input=snapshot,
            text=True,
            stdout=subprocess.PIPE,
            check=True,
        ).stdout
    for path, content in outputs.items():
        if path.read_text() != content:
            path.write_text(content)
            print(f"Updated {path}")


if __name__ == "__main__":
    main()
