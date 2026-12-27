# dde-api packaging source snapshot

This repository is **not** the upstream `dde-api` project.  It is a
build-ready source snapshot maintained for the Gentoo DDE overlay and the
Ubuntu `ubuntu-deepinde` PPA.

## What is in here

- Upstream `dde-api` 6.3.2 source code.
- A complete Go `vendor/` tree, so the project builds offline.
- The patch set from `dde-overlay` already applied to the tree.

The original upstream README is kept as `README.upstream.md` for reference
only; it does not describe this repository.

## Why this repository exists

DDE packaging needs a few small build fixes, and Gentoo and Ubuntu must build
the exact same tree.  Keeping the vendored, patched snapshot here guarantees
both distributions build identical binaries without network access.
