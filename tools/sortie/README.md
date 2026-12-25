# Sortie workers

`Sortiefile` starts 20 identical guild-rebrew workers on
[Sortie](https://github.com/maci0/sortie) 0.33.0 or later. Each can sweep, compile,
lint and link.

```sh
bash tools/sortie/bundle.sh
sortie compose --file tools/sortie/Sortiefile config
sortie compose --file tools/sortie/Sortiefile up -d
```

Run from a clean checkout root whose `HEAD` is pushed. A worker is ready once it has
compiled `0x00495180` to RELOC 625/625 and server `0x10001000` to EXACT 302/302. Its
`~/guild-ready` lists the commit and tool versions. Source `~/guild-env.sh` before
running commands over `sortie ssh`.

## Pinned inputs

| Input | Pinned by |
| --- | --- |
| `provision.sh`, `worker.sh` | `lock` and `profile_lock` in `Sortiefile` |
| uv, three toolchain images, game files, `apt.lock` | `fixed.sums`, locked in `Sortiefile` |
| Ubuntu packages | one `snapshot.ubuntu.com` date and `apt.lock` |
| Python and packages | `.python-version` and `uv.lock` |
| Repository | `git archive` of `HEAD`, recorded in `.base-commit` |
| Locale, time zone, hash seed, compilers | `guild-env.sh`, written by `provision.sh` |

The provider's base VM image is not pinned. Provisioning stops when a package it
installs differs from the lock.

`bundle.sh` reads `uv`, `images.tar.xz`, `image-tags.json` and `deps.tar.xz` from
`$GUILD_SORTIE_INPUTS` (default `~/.cache/guild-vm-stage/inputs`). The game files
and toolchain images are private and stay out of git. `pack-images.sh` builds
`images.tar.xz` from the three per-image archives and stores shared files once.

The bundle is one upload of about 330 MB. Sortie before 0.29.0 cuts any upload off
after two minutes.

After a reviewed change to a pinned input, run `bundle.sh --lock` and commit `Sortiefile`.
