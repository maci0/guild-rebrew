#!/usr/bin/env bash
# worker.sh: sortie profile for a provisioned guild-rebrew worker. Runs one client
# and one server compile, records what was installed, then writes ./ready, which
# the Compose healthcheck waits for. The VM stays up for later `sortie ssh` jobs.
set -euo pipefail
. "$HOME/guild-env.sh"
cd "$HOME/work/guild-rebrew"
check() { # target va expected
  uv run --frozen rebrew test "$2" --target "$1" --no-promote --json 2> /dev/null |
    python3 -I -c 'import json,sys; d=json.load(sys.stdin); r=d.get("results",[d])[0]; got="%s %s/%s" % (r["status"], r["match_count"], r["total"]); print(sys.argv[1], got); sys.exit(got != sys.argv[2])' "$1 $2" "$3"
}
check Europa1400Gold_TL.exe 0x00495180 "RELOC 625/625"
check server.dll 0x10001000 "EXACT 302/302"
out="$OLDPWD"
{
  echo "role=$(cat "$HOME/guild-role")"
  echo "base-commit=$(cat .base-commit)"
  echo "bundle=$(cat "$HOME/stage/fixed.sums" "$HOME/stage/repo.sums" | sha256sum | cut -d' ' -f1)"
  echo "uv=$("$HOME/.local/bin/uv" --version)"
  echo "python=$(uv run --frozen python -c 'import platform; print(platform.python_version())')"
  echo "rebrew=$(uv run --frozen rebrew --version)"
  echo "apt-closure=$(sha256sum "$HOME/guild-apt-installed.txt" | cut -d' ' -f1)"
} > "$HOME/guild-ready"
cp "$HOME/guild-ready" "$out/ready"
cat "$out/ready"
