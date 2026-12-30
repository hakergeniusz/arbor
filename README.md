# Arbor — see where your disk space grows

Arbor is a disk usage analyzer for Linux (GTK4 / libadwaita, Rust): it
scans folders asynchronously and shows sizes, item counts and modification
dates as a sortable tree, plus rings and treemap visualizations. Items can
be opened with the default handler, their path copied, and moved to the
Trash — always behind a mandatory confirmation dialog, with an undo.

Arbor is an **independent, clean-room implementation** of the user-facing
behavior of GNOME Baobab 50.0, built from a black-box behavioral
specification. It contains no upstream code. See `PROVENANCE.md`.

## Build

Dependencies: Rust ≥ 1.85, GTK 4 ≥ 4.10, libadwaita ≥ 1.8, `pkg-config`.

```
cargo build --release
./target/release/arbor            # start page
./target/release/arbor <folder>   # scan that folder (single instance)
```

## Test

```
cargo test                        # unit + scanner tests, no GUI needed
```

GUI validation (Xvfb, hermetic session) and the acceptance scenarios are
described in `docs/09-test-scenarios.md`; implementation evidence in
`docs/FINAL_REPORT.md`.

## Localization

The UI is available in English, Polish, German, French and Spanish.
The language follows `ARBOR_LANG` (explicit override) → `LANGUAGE` →
`LC_ALL` → `LC_MESSAGES` → `LANG` (like gettext); set `ARBOR_LANG=pl` (or `de`, `fr`, `es`, `en`) to override it. Strings live in
`src/i18n.rs` — one match per language, keyed by the English source string,
with English as the fallback. A locale of C/POSIX disables translations entirely (English), matching gettext. Layout notes for translators: every
translation must keep the same `{}` placeholders in the same order as the
English source.

Cached scans are stored under `$XDG_CACHE_HOME/arbor/scans/` and expire
after 12 hours. Opening a folder shows the cached snapshot immediately and
refreshes it in the background; the Refresh button (Ctrl+R) always scans
from disk and never reads the cache.

## Install / packaging

| Format | Location | Status |
|---|---|---|
| Debian | `packaging/debian/` (`dpkg-buildpackage` from repo root) | built by the release workflow |
| RPM | `packaging/rpm/arbor.spec` (`rpmbuild -ba`) | built by the release workflow |
| Arch | `packaging/arch/PKGBUILD` (`makepkg`) | built by the release workflow |
| Flatpak | `packaging/flatpak/io.github.hakergeniusz.Arbor.json` | built by the release workflow |

Release artifacts are built on GitHub Actions by `.github/workflows/release.yml`
(a `v*` tag push or a manual dispatch for an existing tag); see
`packaging/README.md`.

All targets cover `x86_64` and `aarch64` (`arch: any`, `%{rust_tier1_arches}`,
`arch=('x86_64' 'aarch64')`); only `x86_64` was exercised locally.

## Repository layout

```
docs/           Team A behavioral specification (numbered reading order)
screenshots/    Original UI reference screenshots from the observation
src/            Arbor implementation (Rust, GTK4/libadwaita)
data/           desktop file, appstream metainfo, application icon
packaging/      deb / rpm / arch / flatpak packaging
tests/          integration tests (scanner fixtures)
tools/          Team A's observation harness (not used by the implementation)
```

## Documentation

- `ARCHITECTURE.md` — module map, data flow, invariants
- `IMPLEMENTATION_NOTES.md` — decisions, GTK pitfalls, harness notes
- `THIRD_PARTY_LICENSES.md` — dependency license audit (permissive only)
- `CONTRIBUTING.md` — clean-room rules and development workflow
- `LICENSE` — MITNC-1.0-Contributor for the Blood rewrite fork; original MIT and `blood-gtk` MIT notices preserved in `NOTICE` and `LICENSES/`

## License

The Blood rewrite fork under `blood/` is licensed under **MITNC-1.0-Contributor (MIT + NO CLAUDE)** — see [`LICENSE`](LICENSE). The original Arbor code and `blood-gtk` remain under the MIT License; their notices are preserved in [`NOTICE`](NOTICE) and [`LICENSES/`](LICENSES/).

MITNC-1.0-Contributor excludes Anthropic PBC and its affiliates from using
the work, including for model training, evaluation, or product use.
Independent users may still use Claude and Claude Code for their own
non-Anthropic work in ephemeral sessions. See [`AGENTS.md`](AGENTS.md) for the
practical Claude and AI-agent rules.

## Provenance statement

All behavioral knowledge in `docs/` was obtained by interacting with the
installed Baobab 50.0 as an ordinary user inside an isolated Xvfb display
(see `docs/11-provenance-and-observation-log.md`). The implementation
consulted only those documents, the screenshots, and public GTK/Rust
documentation — never upstream source code.
