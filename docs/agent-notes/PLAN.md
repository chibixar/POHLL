# Plan and TODOs

## Current status

Refactoring KURSACH to match the `pohll-courceproject-3sem` structure with Belarusian localization (`lang: "be"`) in `bsuir-core` (`feat/i18n-be`) is **complete**.

## Completed stages

- [x] Э0: `AGENTS.md`, `docs/agent-notes/`, `skills/`.
- [x] Э1: `.gitignore`, archived obsolete files to `archive/`, consolidated `data/` and `task/`, added `bsuir-core` submodule (`feat/i18n-be`, `.gitmodules` URL set to `git@jiigle.dev:sit/bsuir-core.git`).
- [x] Э2: Moved C++ project to root (`src/`, `CMakeLists.txt`), split templates to `.tpp` (`tree.tpp`, `VectorContainer.tpp`), split CLI out of `main.cpp` into `ConsoleUI.{h,cpp}`, added `examples/algorithms.cpp`, verified build and identical output.
- [x] Э3: Modular Belarusian Typst report (`main.typ`, `title.typ`, `task-sheet.typ`, `01-literature-review.typ`, `02-functional-design.typ`, `03-program-modules.typ`, `04-results.typ`, `05-appendices.typ`).
- [x] Э4: Connected Diagramator class diagram (`src/diagramator.json` -> `drawings/classes.typ`) in Appendix А on A1 landscape with `drawing-sheet`.
- [x] Э5: Ported both ГОСТ 19.701-90 flowcharts (`InventoryManager::load_all` -> `drawings/load-all-flow.{json,typ}` with 1 connector pair `А`; `BinaryTree::removeNode` -> `drawings/remove-node-flow.{json,typ}` with 0 connectors) onto A2 portrait `drawing-sheet` in Appendices Б and В.
- [x] Э6--Э9: Reformatted section 3.2 stepwise algorithms, added 2.2/2.3 prose, `listings.typ` (Appendix Г reading `src/*.h`), `refs.yml` (Hayagriva + Belarusian CSL `@key` citations), section 4 + conclusion.
- [x] Э10: Compiled `main.pdf` (38 pages, zero warnings), visually inspected title page, 2-page task sheet, TOC, bibliography, A1 class diagram, and both A2 flowcharts.

## Remaining student tasks

- Push `feat/i18n-be` in `bsuir-core` (and merge to `main`), then update the `bsuir-core` submodule pointer if needed.
- Add console screenshots to section 4 (`04-results.typ`, marked with `// TODO`).
- Optionally re-export `src/diagramator.json` in Diagramator GUI if you want to remove `anonymous_namespace[main.cpp]::EndOfInput` or refine class diagram layout further.
