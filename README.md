# Cartridge

## Build

The project builds one MBC5 Game Boy ROM with external SRAM saves and ROM
banking:

```sh
make
```

Output:

- `Cartridge.gb`

The cartridge contains the shared menu plus Qix, Persona, and Termina. Runtime
bank switching loads only the selected game bank while that game is active.

## Documentation

Project documentation is hosted from `doc/docsify/` using Docsify.

### Requirements

- Node.js and npm installed.

### Launch docs locally

To preview locally:

```sh
npx docsify-cli serve doc/docsify
```

or

```sh
make doc
```

Then open `http://localhost:3000`.

### How to use this docs

- Main docs home page: `doc/docsify/README.md`
- Sidebar navigation: `doc/docsify/_sidebar.md`
- Changelog index: `doc/docsify/CHANGELOGS.md`
- One changelog per page: `doc/docsify/changelogs/`

For changelogs, create one markdown file per entry in `doc/docsify/changelogs/`, then add links in both `CHANGELOGS.md` and `_sidebar.md`.

## Pull request rule

Every pull request targeting `main` must include at least one file change in `doc/`.
This ensures changelog and documentation updates are included with each merged PR.
