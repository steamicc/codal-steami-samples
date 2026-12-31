# Contributing

This repository holds the CODAL samples of the STeaMi board. The drivers go to
[arduino-steami-lib](https://github.com/steamicc/arduino-steami-lib), the model of the board to
[codal-stm32-STEAM32_WB55RG](https://github.com/steamicc/codal-stm32-STEAM32_WB55RG).

## Getting started

Work in the development environment, [codal-steami](https://github.com/steamicc/codal-steami), or build with Docker
alone as the [README](README.md) shows. Then, in the folder of this repository:

```bash
npm ci   # git hooks; needs Node.js 20.17 or later
```

The toolchain image has no Node.js: install the hooks and commit on your machine, not in the dev
container. Without the hooks, the same checks run on each pull request.

## Workflow

1. Open an issue.
2. Create a branch from `main`: `<type>/<kebab-case>`, for example `fix/i2c-scan`.
3. Build the samples you change, and try them on a board when the change can alter how they run.
4. Open a pull request that references the issue (`Closes #N`).
5. It is merged with a squash once the CI is green: its title becomes the commit message.

Branch types: `feat`, `fix`, `docs`, `tooling`, `ci`, `test`, `style`, `chore`, `refactor`.

Never push to `main` directly.

## Commit messages

[Conventional Commits](https://www.conventionalcommits.org), in English, as in the STeaMi
libraries:

```text
<type>(<scope>): <Description with a capital letter and a final period.>
```

- Header of 78 characters at most; no emoji; no attribution line.
- Types: `build`, `chore`, `ci`, `docs`, `feat`, `fix`, `perf`, `refactor`, `revert`, `style`, `test`, `tooling`.
- Scope, optional: `samples`, `common`, `cmake`, `target`, `scripts`, `tests`, `ci`, `docs`, `deps`.

Examples:

```text
fix(samples): Keep the I2C scan away from the reserved addresses.
chore(deps): Use arduino-steami-lib v0.111.3.
```

## Samples

- One folder per sample, `samples/<topic>/<name>/<name>.cpp`, with the names of
  [arduino-steami-sample](https://github.com/steamicc/arduino-steami-sample), and its flag in
  [`samples/main.cpp`](samples/main.cpp).
- Use the `Steami` object, which knows the three revisions of the board, rather than one chip.
- Code that several samples share goes to [`samples/common/`](samples/common/). The part that does not need the board is
  tested by [`tests/test_common.cpp`](tests/test_common.cpp).

## Checks

| Workflow | What |
| --- | --- |
| `codal-buildpr` | lint of the workflows, tests of the common code, build with the latest libraries and with the locked ones; `ci-ok` is green when they all are |
| `check-commits` | branch name, commit messages |
| `pr-title` | pull request title |
| `Static Analysis Report` | cppcheck, as a report |

After a merge, `codal-buildtarget` builds each sample.
