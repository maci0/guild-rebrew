# Sortie workers

`Sortiefile` starts guild-rebrew compile workers on [Sortie](https://github.com/maci0/sortie):
19 `sweep` VMs and one `gate` VM, which adds the lint and server-gate tools.

```sh
bash tools/sortie/bundle.sh sweep
bash tools/sortie/bundle.sh gate
sortie compose --file tools/sortie/Sortiefile config
sortie compose --file tools/sortie/Sortiefile up -d
```

Run from a clean checkout root whose `HEAD` is pushed. `up` returns once each
worker has compiled `0x00495180` to RELOC 625/625 and server `0x10001000` to
EXACT 302/302. Its `~/guild-ready` lists the commit and tool versions.
Source `~/guild-env.sh` before running commands over `sortie ssh`.

## Pinned inputs

| Input | Pinned by |
| --- | --- |
| `provision.sh`, `worker.sh` | `lock` and `profile_lock` in `Sortiefile` |
| uv, three toolchain images, game files, apt lists | `fixed.sums`, locked in `Sortiefile` |
| Ubuntu packages | one `snapshot.ubuntu.com` date and `apt-<role>.lock` |
| Python and packages | `.python-version` and `uv.lock` |
| Repository | `git archive` of `HEAD`, recorded in `.base-commit` |
| Environment | `env.sh`, same values as `.githooks/pre-push` |

The provider's base VM image is not pinned. Provisioning stops when a package it
installs differs from the lock.

`bundle.sh` reads `uv`, `unshare-pp.tar.xz`, `unshare-sp5.tar.xz`,
`unshare-crt.tar.xz`, `image-tags.json` and `deps.tar.xz` from
`$GUILD_SORTIE_INPUTS` (default `~/.cache/guild-vm-stage/inputs`). The game files
and toolchain images are private and stay out of git.

After a reviewed change to a pinned input, rerun `bundle.sh` for both roles, then
`lock.sh`, and commit `Sortiefile`.
