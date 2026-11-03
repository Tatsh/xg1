# Agents and AI guidance

Read [.claude/rules/general.md](.claude/rules/general.md) in full before editing repository files,
then every other rule relevant to the changed paths. Read an applicable agent or skill before
following its workflow. Use the same rules with every assistant.

Read [.claude/rules/reconstruction.md](.claude/rules/reconstruction.md) before any source,
ROM, Ghidra, disassembly, or matching-tool work. Apply it throughout the task.

## Rules

| File                                              | Scope                                      |
| ------------------------------------------------- | ------------------------------------------ |
| [general](.claude/rules/general.md)               | Project-wide conventions                   |
| [reconstruction](.claude/rules/reconstruction.md) | Binary evidence, types, and reconstruction |
| [comments](.claude/rules/comments.md)             | Source comments                            |
| [json-yaml](.claude/rules/json-yaml.md)           | JSON and YAML                              |
| [toml-ini](.claude/rules/toml-ini.md)             | TOML and INI                               |
| [markdown](.claude/rules/markdown.md)             | Markdown                                   |
| [prose](.claude/rules/prose.md)                   | Documentation and prose                    |

## Agents and skills

Run commit preparation in the current agent. Do not launch agents for commits. Keep pre-commit
hooks enabled and follow [the commit skill](.claude/skills/ci/SKILL.md).

- [qa-fixer](.claude/agents/qa-fixer.md) runs formatting and QA.
- [markdownlint-fixer](.claude/agents/markdownlint-fixer.md) fixes Markdown lint errors.
- [copy-editor](.claude/agents/copy-editor.md) reviews prose.
- [workflow-shellcheck](.claude/agents/workflow-shellcheck.md) checks workflow shell commands.
- [prose-lint](.claude/skills/prose-lint/SKILL.md) audits prose against the prose rules.
- [ci](.claude/skills/ci/SKILL.md) defines commit scope, messages, checks, and signing.

## Ghidra access

Only access `extreme-g.extended.z64` through `http://127.0.0.1:8090`. Specify
`program=extreme-g.extended.z64` on every program query. Never rely on the active program.
Correct verified names, types, and function boundaries in Ghidra as reconstruction proceeds.
Never request or use decompiler output. Do not access Extreme-G 2 or PC binaries.
Commit verified increments frequently.
