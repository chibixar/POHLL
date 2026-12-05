# Plan and TODOs

## Current status

Refactoring KURSACH to match the `pohll-courceproject-3sem` structure with Belarusian localization in `bsuir-core` (`feat/i18n-be`).

## Accepted decisions

- Report language: Belarusian (`lang: "be"` in `bsuir-core`).
- `bsuir-core` submodule: remote `git@jiigle.dev:sit/bsuir-core.git` (currently pinned to local `feat/i18n-be` commit until pushed).
- Obsolete files archived in `archive/` rather than permanently deleted.
- Flowcharts (section 3.1 + appendices): `InventoryManager::load_all` (`load-all-flow`) and `BinaryTree::removeNode` (`remove-node-flow`), ported from `archive/docx/fig_5_1.svg` and `fig_5_2.svg` to `bsuir-core/src/block-schemes/lib.typ` on A2 portrait with `drawing-sheet`, at most one pair of same-letter connectors per flowchart.
- Stepwise algorithms (section 3.2): `InventoryManager::add` and `InventoryManager::save_all`.
- Drawing sheet metadata: author `Мінкевіч`, reviewer `Кавальчук`, group `ЭВМ, гр. 550503`, code `БДУІР КР 6-05-0611-05 316 ПЗ`.
- Bibliography: `refs.yml` (Hayagriva) + `bsuir-core` CSL, automatic `@key` citations.
- Code refactoring: `shop/` moved to root (`src/`, `data/`, `CMakeLists.txt`), template implementations in `.tpp`, `main.cpp` split into CLI/menu modules, behavior preserved.
- `examples/` and `skills/` included.

## Next steps

- [ ] Э0: Notes and `AGENTS.md` + `skills/`.
- [ ] Э1: `.gitignore`, archive obsolete files, consolidate `data/`, `task/`, add `bsuir-core` submodule.
- [ ] Э2: Move C++ to `src/`, split templates into `.tpp`, split `main.cpp`, verify build and behavior.
- [ ] Э3: Modular Typst files (`main.typ`, `title.typ`, `task-sheet.typ`, `01..05-*.typ`, `refs.yml`, `listings.typ`).
- [ ] Э4: Class diagram (`src/diagramator.json` -> `drawings/classes.typ`).
- [ ] Э5: Flowcharts (`drawings/load-all-flow.{json,typ}`, `drawings/remove-node-flow.{json,typ}`).
- [ ] Э6--Э9: Polish 3.2, 2.3 (class descriptions), listings, references, section 4 placeholder.
- [ ] Э10: Compile `main.pdf`, visually inspect pages and drawings, verify C++ build.
