#!/usr/bin/env bash
# bundle.sh ROLE [OUT]: assemble the worker inputs for tools/sortie/Sortiefile from
# local caches. The fixed inputs (uv, toolchain images, game files, apt pins) hash
# to the same bundle.sums on every host; the repo tarball is the current HEAD.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
role="${1:?usage: bundle.sh sweep|gate [OUT]}"
out="${2:-.scratch/sortie-$role}"
src="${GUILD_SORTIE_INPUTS:-$HOME/.cache/guild-vm-stage/inputs}"
case "$role" in sweep | gate) ;; *) echo "role must be sweep or gate" >&2; exit 1 ;; esac
rm -rf "$out"; mkdir -p "$out"
for f in uv unshare-pp.tar.xz unshare-sp5.tar.xz unshare-crt.tar.xz image-tags.json deps.tar.xz; do
  [ -f "$src/$f" ] || { echo "missing $src/$f (see tools/sortie/README.md)" >&2; exit 1; }
  ln "$src/$f" "$out/$f" 2> /dev/null || cp "$src/$f" "$out/$f"
done
cp tools/sortie/env.sh tools/sortie/apt-sweep.txt tools/sortie/apt-gate.txt tools/sortie/apt-sweep.lock tools/sortie/apt-gate.lock "$out/"
echo "$role" > "$out/role"
# The fixed inputs, without the repo tarball, so the digest is stable per role.
(cd "$out" && sha256sum -- * | grep -v ' fixed.sums$' | LC_ALL=C sort -k2) > "$out/fixed.sums"
rev=$(git rev-parse HEAD)
git archive --prefix=guild-rebrew/ --add-virtual-file=guild-rebrew/.base-commit:"$rev" HEAD | xz -T2 -3 > "$out/repo.tar.xz"
(cd "$out" && sha256sum -- * | grep -v -e ' SHA256SUMS$' | LC_ALL=C sort -k2) > "$out/SHA256SUMS"
echo "bundle $role at $rev: fixed $(sha256sum "$out/fixed.sums" | cut -d' ' -f1)"
