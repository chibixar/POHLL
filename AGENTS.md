# Інфармацыйная сістэма па продажы камп'ютарных камплектуючых (KURSACH)

## Working rules

- The student decides application scope and substantive report wording. Ask when a choice affects either, and disclose any assumptions you make.
- Check the command, its side effects, and its target environment before running it. Always specify the working directory.
- Local `cmake` builds, git status/diff, and small local commits (without `push` and without `Co-authored-by`) are permitted during refactoring. Ask for explicit permission before permanently deleting files; archive obsolete files into `archive/` first.
- After editing Typst, compile from `main.typ` with `typst compile main.typ`. You may update `main.pdf` without a separate notice. Report compilation problems and material limitations.
- Keep plans and notes in `docs/agent-notes/`. Record important style rules, accepted decisions, and open questions in the relevant Markdown file as work progresses. Update the links below when a note is added or renamed.

## Report

- Write concise, impersonal Belarusian (`lang: "be"`). Keep open design questions in the notes. Include technical details the student has agreed to and can explain.
- Highlight C++ class and method names in report prose with italics (via the `main.typ` prose rule). Do not use Typst backtick markup to display them in monospace.
- Use the assignment sheet (`task/Заданне_на_курсавую_працу.docx`) for the report structure and СТП 01-2024 for formatting. Read the report guide before editing Typst.
- Use Typst labels and references for sources (`refs.yml` + `@key`), figures, tables, and appendices. Use `--` for an en dash, `- ` for a simple list item, and a single hyphen inside words.

## Project notes

- [Session memory and handoff](docs/agent-notes/MEMORY.md) for quick continuation context, commands, and conventions.
- [Defense preparation guide](docs/agent-notes/defense.md) for the defense speech, architecture walkthrough, C++/OOP theory, and Q&A.
- [Plan and TODOs](docs/agent-notes/PLAN.md) for the current stopping point and next steps.
- [Refactoring plan](docs/agent-notes/REFACTORING-PLAN.md) for the full refactoring specification and accepted decisions.
- [Report structure, writing, and Typst](docs/agent-notes/report-guide.md) before editing or checking the report.
- [bsuir-core Belarusian i18n](docs/agent-notes/bsuir-core-i18n-prompt.md) for the library localization requirements.
