#!/usr/bin/env bash
# lock.sh: write the current profile, setup and fixed-input digests into Sortiefile.
# Run after a reviewed change to worker.sh, provision.sh or a bundle input.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
file=tools/sortie/Sortiefile
digest() { sha256sum "$1" | cut -d' ' -f1; }
profile=$(sortie -o json lock ./tools/sortie/worker.sh | python3 -I -c 'import json,sys; print(json.load(sys.stdin)["profile_lock"])')
sed -i -E \
  -e "s#^( *profile_lock:).*#\1 $profile#" \
  -e "s#^( *\./tools/sortie/provision\.sh:).*#\1 $(digest tools/sortie/provision.sh)#" \
  -e "s#^( *\./\.scratch/sortie-sweep/fixed\.sums:).*#\1 $(digest .scratch/sortie-sweep/fixed.sums)#" \
  -e "s#^( *\./\.scratch/sortie-gate/fixed\.sums:).*#\1 $(digest .scratch/sortie-gate/fixed.sums)#" "$file"
