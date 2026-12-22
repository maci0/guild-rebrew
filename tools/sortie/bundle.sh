#!/usr/bin/env bash
# bundle.sh [--lock]: assemble the worker inputs for tools/sortie/Sortiefile in .scratch/sortie.
# fixed.sums covers everything except the repository tarball, so its digest stays the
# same until a pinned input changes. The bundle is split because sortie gives each
# upload two minutes, and all workers upload at once.
# --lock also writes the current digests into Sortiefile, after a reviewed change to
# worker.sh, provision.sh or a pinned input.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
parts=24 # one upload entry each in Sortiefile
out=.scratch/sortie
src="${GUILD_SORTIE_INPUTS:-$HOME/.cache/guild-vm-stage/inputs}"
rm -rf "$out"; mkdir -p "$out/stage"
for f in uv images.tar.xz image-tags.json deps.tar.xz; do
  [ -f "$src/$f" ] || { echo "missing $src/$f (see tools/sortie/README.md)" >&2; exit 1; }
  ln "$src/$f" "$out/stage/$f" 2> /dev/null || cp "$src/$f" "$out/stage/$f"
done
cp tools/sortie/apt.lock "$out/stage/"
(cd "$out/stage" && sha256sum -- * | LC_ALL=C sort -k2) > "$out/fixed.sums"
rev=$(git rev-parse HEAD)
git archive --prefix=guild-rebrew/ --add-virtual-file=guild-rebrew/.base-commit:"$rev" HEAD | xz -T2 -3 > "$out/stage/repo.tar.xz"
(cd "$out/stage" && sha256sum repo.tar.xz) > "$out/repo.sums"
tar -C "$out/stage" -cf "$out/bundle.tar" .
split -d -n "$parts" "$out/bundle.tar" "$out/part"
rm -rf "$out/bundle.tar" "$out/stage"
echo "bundle at $rev: fixed $(sha256sum "$out/fixed.sums" | cut -d' ' -f1)"
if [ "${1:-}" = --lock ]; then
  digest() { sha256sum "$1" | cut -d' ' -f1; }
  profile=$(sortie -o json lock ./tools/sortie/worker.sh | python3 -I -c 'import json,sys; print(json.load(sys.stdin)["profile_lock"])')
  sed -i -E \
    -e "s#^( *profile_lock:).*#\1 $profile#" \
    -e "s#^( *\./tools/sortie/provision\.sh:).*#\1 $(digest tools/sortie/provision.sh)#" \
    -e "s#^( *\./\.scratch/sortie/fixed\.sums:).*#\1 $(digest $out/fixed.sums)#" tools/sortie/Sortiefile
fi
