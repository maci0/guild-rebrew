#!/usr/bin/env bash
# provision.sh: sortie setup step that turns a fresh Ubuntu 24.04 VM into a
# guild-rebrew worker. Joins the uploaded bundle parts (see bundle.sh) and checks
# every input against fixed.sums (locked in Sortiefile) and repo.sums.
set -euo pipefail
stage="$HOME/stage"
snapshot=20261222T000000Z
cat "$stage"/part?? | tar -xf - -C "$stage"
(cd "$stage" && sha256sum -c --quiet --strict fixed.sums repo.sums)
rm -f "$stage"/part??

# SOURCE_DATE_EPOCH stays unset: with 0, Wine fails every compile, and CMakeLists.txt
# already sets it for the build steps that use it. The VM's c++ is clang without
# libstdc++; angr's native parts need GCC.
cat > "$HOME/guild-env.sh" <<'E'
unset SOURCE_DATE_EPOCH
export LC_ALL=C TZ=UTC PYTHONHASHSEED=0
export PATH="$HOME/.local/bin:$PATH"
export CC=gcc CXX=g++
export UV_FROZEN=1 UV_NO_PROGRESS=1
export DEBIAN_FRONTEND=noninteractive
E
. "$HOME/guild-env.sh"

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
mapfile -t want < "$stage/apt.lock"
before=$(mktemp); after=$(mktemp)
dpkg-query -W -f '${Package}=${Version}\n' | sort > "$before"
"${apt[@]}" install -y --no-install-recommends --allow-downgrades "${want[@]}" > /dev/null
dpkg-query -W -f '${Package}=${Version}\n' | sort > "$after"
comm -13 "$before" "$after" > "$HOME/guild-apt-installed.txt"
# Every locked version is present, and nothing outside the lock was installed.
if [ -n "$(comm -23 <(sort "$stage/apt.lock") "$after")" ] || [ -n "$(comm -13 <(sort "$stage/apt.lock") "$HOME/guild-apt-installed.txt")" ]; then
  echo "installed packages differ from apt.lock:" >&2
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
uv sync --frozen --extra dev -q
uv run --frozen rebrew init --refresh-agents > /dev/null
