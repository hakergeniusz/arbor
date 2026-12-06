#!/usr/bin/env bash
# Runs INSIDE archlinux (driven by .github/workflows/release.yml, /src is the
# read-only repo checkout, /out the artifact dir): install the build deps,
# build and test the package with makepkg as an unprivileged user, and copy
# the pacman-installable package out.
# Usage: in-arch.sh v51.0.0-beta.3
set -euxo pipefail
tag="$1"
src="${SRC:-/src}"
out="${OUT:-/out}"

pacman -Syu --noconfirm --needed \
    base-devel rust gtk4 libadwaita pkgconf

# makepkg refuses to run as root
useradd -m builder
work=/work
mkdir -p "$work"
cp "$src/packaging/arch/PKGBUILD" "$work/"
cp "$src/dist/arbor-${tag}.tar.gz" "$work/"
chown -R builder "$work"

runuser -u builder -- bash -lc 'cd /work && makepkg -p PKGBUILD -f --noconfirm'

mkdir -p "$out"
cp /work/arbor-*.pkg.tar.zst "$out/"
