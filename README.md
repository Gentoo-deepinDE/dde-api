# dde-api packaging source snapshot

This repository is **not** the upstream `dde-api` project.  It is a
build-ready source snapshot maintained for the Gentoo DDE overlay and the
Ubuntu `ubuntu-deepinde` PPA.

## What is in here

- Upstream `dde-api` 6.3.1 source code.
- A complete Go `vendor/` tree, so the project builds offline.
- The patch set from `dde-overlay` already applied to the tree.

The original upstream README is kept as `README.upstream.md` for reference
only; it does not describe this repository.

## Why this repository exists

The upstream tree uses Go modules that would otherwise be fetched at build
time, and DDE packaging needs a few small build fixes.  Gentoo and Ubuntu
must build the exact same tree, so the vendored, patched snapshot is kept
here and used by both.

## Where the pieces live

| Piece | Location |
|---|---|
| Upstream project | https://github.com/linuxdeepin/dde-api |
| Patch source of truth | https://github.com/Gentoo-deepinDE/dde-overlay (`dde-base/dde-api/files/`) |
| Ubuntu packaging | https://github.com/Gentoo-deepinDE/ubuntu-dde (`packages/dde-api/`) |
| This snapshot | tag `6.3.1` of this repository |

Patches are authored and reviewed in `dde-overlay` first.  This repository
only carries the merged result.  Ubuntu packaging consumes the tag as its
`.orig.tar.gz`; it does not carry a second copy of the patch.

## Building

```bash
export GO111MODULE=on
export GOFLAGS=-mod=vendor
export GOPROXY=off
go build ./...
```

The Ubuntu package uses the same flags and additionally runs the upstream
install targets.

## Versioning

Tags follow the upstream release plus the packaging snapshot revision, for
example `6.3.1`.  When the overlay patch set changes, the tag is rebuilt and
the Ubuntu source package is regenerated from the new tag.

## Acknowledgements

Upstream `dde-api` is developed by Deepin / UnionTech and contributors:
https://github.com/linuxdeepin/dde-api

The patch set and build decisions come from the Gentoo DDE community:
https://github.com/Gentoo-deepinDE/dde-overlay
