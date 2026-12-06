# Plan and TODOs

## Current status

Full refactoring and report assembly for `KURSACH` are **complete**. `main.pdf` compiles cleanly (80 pages, zero warnings) with Belarusian localization (`lang: "be"`) via `bsuir-core` (`feat/i18n-be`).

## Completed work

- **Repository & submodule**: `.gitignore`, obsolete files archived under `archive/`, `data/` consolidated, `task/` created, `bsuir-core` added as submodule (`.gitmodules` points to `git@jiigle.dev:sit/bsuir-core.git`; currently pinned to local `feat/i18n-be` commit `51dfac4` which includes Belarusian i18n + `vedomost`).
- **C++ project**: moved from `shop/` to root (`src/`, `CMakeLists.txt`), template implementations split into `tree.tpp` and `VectorContainer.tpp`, CLI extracted from `main.cpp` into `ConsoleUI.{h,cpp}`, `examples/algorithms.cpp` added, verified identical runtime behavior.
- **Typst report**:
  - `title.typ`: Belarusian `title-page(kind: "course-project", lang: "be")`.
  - `task-sheet.typ`: 2-page Belarusian assignment sheet with 7-row 100% schedule, 3 graphics items, and defense dates.
  - `main.typ`: `stp.with(lang: "be", line-spacing: 18pt)`, aligned `ЗМЕСТ` numbers (`grid(align: left + bottom)`), 1-page `Уводзіны` (page 5).
  - `01-literature-review.typ`: 2-page Section 1 (`1.1`, `1.2`, `1.3`, pages 6--7) with all 9 `@key` citations.
  - `02-functional-design.typ`: Section 2 with unbreakable `file-table` (`figure(table(...))`, Tables 2.1--2.8 without page splits), 2.2 class diagram overview, 2.3 class descriptions.
  - `03-program-modules.typ`: Section 3 with 3.1 flowchart descriptions and 3.2 stepwise algorithms (`InventoryManager::add`, `InventoryManager::save_all`) without leading list dashes.
  - `04-results.typ`: Section 4 with 5 real terminal screenshots (`images/01_main_menu.png` .. `05_add_undo.png`) and `Заключэнне`.
  - `refs.yml`: 9 Hayagriva entries rendered with `bsuir-core` Belarusian CSL.
  - `05-appendices.typ`:
    - A4 separator cover sheet before each graphical appendix (Дадатак А, Б, В), followed by clean drawing sheets (`font: "GOST type A"`):
      - Дадатак А (A1 landscape, `ПД1`): full GOST UML class diagram (`drawings/classes.typ`, all 29 program types including `BasicIterator<U>`, `Node`, `SkuRecord`, `CategoryInfo`, `EndOfInput`, and `Department`/`SortKey`/`Role` enums; orthogonal inheritance, composition, association, and dependency arrows; 0 crossings, 0 overlaps).
      - Дадатак Б (A2 portrait, `ПД2`): `InventoryManager::load_all` flowchart (`drawings/load-all-flow.{json,typ}`, 1 connector pair `А`).
      - Дадатак В (A2 portrait, `ПД3`): `BinaryTree::removeNode` flowchart (`drawings/remove-node-flow.{json,typ}`, 0 connectors).
    - Дадатак Г: full program source listings (`listings.typ` — all 24 `src/*.{h,tpp,cpp}` files at `10pt`).
    - Final page: `Ведамасць дакументаў` (`Д1`) via `bsuir-core`'s `vedomost` component (GOST 2.104 Form 2, 40 mm stamp, `GOST type A`, automatic page count).

## Remaining student tasks

- Push `feat/i18n-be` in `/home/chibixar/Documents/Arkadz/BSUIR/slav_typst/bsuir-core` (and merge to `main` when ready), then push `KURSACH`.
- Review `main.pdf` before submission; adjust any wording or dates if needed.
