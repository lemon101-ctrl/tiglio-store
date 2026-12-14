# Tiglio Store

The app catalogue of **Tiglio OS**, a small operating system written from scratch.
The OS reads `catalog.txt` from this repository, downloads the app you choose,
checks its size and SHA-256, and installs it.

## Who can publish

Only the maintainer publishes apps and changes files in this repository.
Pull requests with apps are not merged automatically and may be closed without review.

## Rules for every app

- Free of charge: no paid content, ads or in-app purchases.
- No malware, no hidden behaviour, nothing that damages the user's data.
- No collection or transmission of personal data.
- Only original work, or content whose license allows redistribution (credit it).
- Nothing illegal, hateful, sexual or targeting real people.
- The source of the app is in `src/`.
- GitHub's Terms of Service and Acceptable Use Policies apply.

Report a problem with an app by opening an issue; it will be reviewed and the app removed if needed.

## Privacy

This project collects nothing. Downloads come straight from GitHub, which receives
your IP address as for any web request (see GitHub's privacy statement).

## Files

| Path | Content |
|---|---|
| `catalog.txt` | one app per line: `id\|version\|category\|type\|bytes\|sha256\|author\|name it\|name en\|text it\|text en` (Latin-1) |
| `apps/` | what the OS downloads: `.tig` programs and `.semi` sources |
| `src/` | sources |

## Licenses

MIT (see `LICENSE`). The `.tig` apps written in C contain glyphs rendered from
Noto Sans, (c) The Noto Project Authors, SIL Open Font License 1.1.

The apps are provided "as is", without warranty.
