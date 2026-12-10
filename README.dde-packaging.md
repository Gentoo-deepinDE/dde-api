# DDE packaging source snapshot

This repository is a standalone source snapshot used by the Gentoo DDE
overlay and the Ubuntu `ubuntu-deepinde` PPA.  It is not a GitHub fork.

- Upstream: https://github.com/linuxdeepin/dde-api
- Upstream tag: 6.3.0
- Go modules are vendored so the tree builds without network access.
- Patches applied here are maintained in
  https://github.com/Gentoo-deepinDE/dde-overlay
  (`dde-base/dde-api/files/`).

The overlay is the source of truth for patches.  The Ubuntu packaging lives
in https://github.com/Gentoo-deepinDE/ubuntu-dde and consumes this tree as
its `.orig.tar.gz`.
