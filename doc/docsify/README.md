# Cartridge Documentation

This documentation site is powered by Docsify.

## Current Build Shape

The project builds three split MBC5 ROMs with external SRAM saves:

- `Qix.gb`
- `Persona.gb`
- `Termina.gb`

See [Build And Cartridge Layout](technical/build-cartridges.md) for the source
groups, registry filtering, and save-file behavior.

## Run locally

```sh
npx docsify-cli serve doc/docsify
```

Open `http://localhost:3000`.

## PR changelog policy

Every pull request merged into `main` must include at least one change inside `doc/`.

Use changelogs to describe what changed.

Each changelog entry must be a dedicated page inside `changelogs/` and linked from:

- `CHANGELOGS.md`
- `_sidebar.md`
