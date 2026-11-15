# Commit

Create small, verified Git commits for pending changes. Perform the workflow in the current
agent. Do not launch agents for commit preparation, prose review, formatting, QA, or committing.
Pre-commit hooks must run normally.

## Context

Inspect unstaged changes, staged changes, untracked files, and recent commit messages before
choosing the commit scope. Independent reads may run in parallel:

```shell
git diff
git diff --cached
git status --short
git log --no-merges --format='%s%n%b---' -20
```

Read the applicable `.claude/rules/` files. Reconstruction changes must follow
[reconstruction.md](../../rules/reconstruction.md).

## Checks

- Review comments, documentation, and strings directly against the prose rules.
- Run `yarn format` and `yarn qa` directly. Fix failures before committing.
- For source, header, compiler-option, or symbol changes, run the relevant cross build and
  `.sbclaude-venv/bin/python .wiswa-ci/match.py`.
- For matching-tool changes, run the affected matching command against the reference ROM and
  inspect its output in `.wiswa-ci/`.
- Update `CHANGELOG.md` for user-facing behaviour, CLI, public API, or installation changes.
  Skip changelog changes for instructions, CI configuration, documentation, formatting, and
  internal refactors without behaviour changes.
- Regenerate `PROGRESS.md` and detailed tables every commit with
  `.sbclaude-venv/bin/python .wiswa-ci/progress/progress.py`, following the reconstruction rules.
  Store detailed evidence in `.wiswa-ci/`.
- Never weaken checks, change reference data, or bypass hooks to obtain a successful commit.

## Grouping

Commit related changes together. Split unrelated components and separate refactors from bug fixes.
Tests for a change belong with the change. `CHANGELOG.md` and `.vscode/dictionary.txt` do not
determine the component unless committed alone. Do not include unrelated pending files.

## Message format

```text
component: short imperative description

Optional body explaining why. Wrap at 72 characters. Include useful
validation evidence without inventing results or issue references.

Signed-off-by: Author Name <email>
```

- Use a lowercase component and lowercase text after the colon, except proper nouns.
- Limit the subject to 72 characters and omit its final period.
- Use imperative verbs such as `add`, `fix`, `match`, `update`, and `remove`.
- A single source file uses its basename without `src/` or extension, such as `racerweapon:`.
- Multiple source files use `src:`. One subsystem may use its component, such as `audio:`.
- Instructions across several locations and top-level configuration use `project:`.
- One workflow uses `workflows/name:`; several workflows use `workflows/*:`.
- Instructions only under `.claude/` use `claude:` or the specific agent or skill name.
- A lone changelog uses `changelog:`. A lone dictionary uses `dictionary:`.
- Add issue and attribution trailers only when applicable. `git commit -s` adds sign-off.

## Commit procedure

Run each command separately, without chaining commands or using a commit script.

1. Stage specific paths with `git add`. Never use `git add .` or `git add -A`.
2. Create a unique message file with `mktemp .wiswa-ci/message-XXXXXXXX`.
3. Write the message with `apply_patch` or another file-editing tool, not shell redirection.
4. Run `git commit -S -s -F <message-file>`. Keep pre-commit hooks enabled.
5. If a hook changes files or fails, inspect the result, fix the issue directly, re-stage the
   relevant paths, and retry. Do not launch agents.
6. After the commit, inspect `git status` and the new commit. Distinguish committed changes from
   unrelated pending work. Verify the signature when reporting a signed commit.

Amend an unpublished commit when a correction is logically part of that commit. Create a new
commit for a distinct change. Never use `--no-verify`, `--no-gpg-sign`, or push without an explicit
user instruction. If there are no changes, do nothing.
