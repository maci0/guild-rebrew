#!/usr/bin/env bash
# provision.sh: sortie setup step that turns a fresh Ubuntu 24.04 VM into a
# guild-rebrew worker. Joins the uploaded bundle parts (see bundle.sh) and checks
# every input against fixed.sums (locked in Sortiefile) and repo.sums. Apt resolves
# from one snapshot.ubuntu.com date, and the installed versions must equal
# apt-<role>.lock. role-<role>.sh wrote the role.
set -euo pipefail
stage="$HOME/stage"
snapshot=20261222T000000Z
role=$(cat "$HOME/guild-role")
case "$role" in sweep | gate) ;; *) echo "unknown role '$role'" >&2; exit 1 ;; esac
cat "$stage"/part?? | tar -xf - -C "$stage"
(cd "$stage" && sha256sum -c --quiet --strict fixed.sums repo.sums)
rm -f "$stage"/part??
. "$stage/env.sh"
cp "$stage/env.sh" "$HOME/guild-env.sh"
grep -qxF '. "$HOME/guild-env.sh"' "$HOME/.profile" 2>/dev/null || echo '. "$HOME/guild-env.sh"' >> "$HOME/.profile"

# Apt: only the pinned snapshot, never the live mirrors or the image's extra sources.
aptdir="$HOME/.guild-apt"
mkdir -p "$aptdir/parts" "$aptdir/lists/partial" "$aptdir/cache/archives/partial"
cat > "$aptdir/parts/snapshot.sources" <<S
Types: deb
URIs: https://snapshot.ubuntu.com/ubuntu/$snapshot/
Suites: noble noble-updates noble-security
Components: main universe
Signed-By: /usr/share/keyrings/ubuntu-archive-keyring.gpg
S
apt=(sudo -n apt-get -o "Dir::Etc::SourceList=/dev/null" -o "Dir::Etc::SourceParts=$aptdir/parts"
  -o "Dir::State::Lists=$aptdir/lists" -o "Dir::Cache=$aptdir/cache" -o "APT::Sandbox::User=root" -qq)
"${apt[@]}" update
mapfile -t want < <(cat "$stage/apt-sweep.txt"; [ "$role" = gate ] && cat "$stage/apt-gate.txt" || true)
before=$(mktemp); after=$(mktemp)
dpkg-query -W -f '${Package}=${Version}\n' | sort > "$before"
"${apt[@]}" install -y --no-install-recommends --allow-downgrades "${want[@]}" > /dev/null
dpkg-query -W -f '${Package}=${Version}\n' | sort > "$after"
comm -13 "$before" "$after" > "$HOME/guild-apt-installed.txt"
lock="$stage/apt-$role.lock"
if ! diff <(sort "$lock") <(comm -12 <(sort "$lock") "$after") > /dev/null || [ -n "$(comm -13 <(sort "$lock") "$HOME/guild-apt-installed.txt")" ]; then
  echo "apt closure differs from apt-$role.lock; installed set:" >&2
  cat "$HOME/guild-apt-installed.txt" >&2
  exit 1
fi

# Toolchain, repository and Python environment.
mkdir -p "$HOME/.local/bin" "$HOME/.cache/rebrew" "$HOME/work" "$HOME/sweep"
install -m 0755 "$stage/uv" "$HOME/.local/bin/uv"
tar -xJf "$stage/images.tar.xz" -C "$HOME/.cache/rebrew"
# pack-images.sh hardlinks files shared by the images; give each image its own copies.
for d in "$HOME"/.cache/rebrew/experimental-unshare/images-v2/*/; do
  d=${d%/}
  cp -a "$d" "$d.own"
  chmod -R u+w "$d"
  rm -rf "$d"
  mv "$d.own" "$d"
done
cp "$stage/image-tags.json" "$HOME/.cache/rebrew/experimental-unshare/image-tags.json"
cd "$HOME/work"
rm -rf guild-rebrew guild-rebrew-deps
tar -xJf "$stage/repo.tar.xz"
tar -xJf "$stage/deps.tar.xz"
(cd guild-rebrew-deps && sha256sum -c --quiet SHA256SUMS)
(cd guild-rebrew && git init -q && git add -A && git -c user.name=vm -c user.email=vm@localhost commit -qm base)
python3 -I guild-rebrew-deps/install.py guild-rebrew > /dev/null
cd guild-rebrew
if [ "$role" = gate ]; then uv sync --frozen --extra dev -q; else uv sync --frozen -q; fi
uv run --frozen rebrew init --refresh-agents > /dev/null
