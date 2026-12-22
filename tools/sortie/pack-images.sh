#!/usr/bin/env bash
# pack-images.sh PP SP5 CRT OUT: merge the three toolchain image archives into one
# tar.xz. Files with equal content, mode, owner and mtime become hardlinks, so the
# shared Wine and Ubuntu files are stored once. provision.sh separates them again.
set -euo pipefail
work=$(mktemp -d "${TMPDIR:-$HOME/.cache}/guild-pack.XXXXXX")
trap 'chmod -R u+rwX "$work"; rm -rf "$work"' EXIT
for f in "$1" "$2" "$3"; do tar -xJf "$f" -C "$work"; done
python3 -I - "$work/experimental-unshare/images-v2" <<'P'
import hashlib, os, stat, sys

root, seen, saved = sys.argv[1], {}, 0
for d, dirs, files in os.walk(root):
    dirs.sort()
    for name in sorted(files):
        p = os.path.join(d, name)
        s = os.lstat(p)
        if not stat.S_ISREG(s.st_mode) or not s.st_size or s.st_nlink > 1:
            continue
        with open(p, "rb") as fh:
            digest = hashlib.file_digest(fh, "sha256").digest()
        key = (digest, s.st_mode, s.st_uid, s.st_gid, s.st_mtime_ns)
        first = seen.setdefault(key, p)
        if first != p:
            parent = os.stat(d)
            os.unlink(p)
            os.link(first, p)
            os.utime(d, ns=(parent.st_atime_ns, parent.st_mtime_ns))
            saved += s.st_size
print(f"deduplicated {saved >> 20} MiB")
P
LC_ALL=C tar --sort=name --numeric-owner --owner=0 --group=0 --exclude=image-tags.json --exclude=prepare.lock \
  -C "$work" -cf - experimental-unshare | xz -6 -T4 --block-size=64MiB > "$4"
sha256sum "$4"
