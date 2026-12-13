# Session Memory & Handoff (KURSACH)

## Repositories & Branches

- Main project: `/home/chibixar/Documents/Arkadz/BSUIR/2/PNAYAVU/KURSACH` (branch `main`, local commits not pushed).
- Linked library source: `/home/chibixar/Documents/Arkadz/BSUIR/slav_typst/bsuir-core` (HEAD `551ec9f`: Belarusian i18n + localized `vedomost` + GOST zone-grid alignment, `lit`, and proportional `unit` sizing for `drawing-sheet` and `block-schemes`).
- Submodule `KURSACH/bsuir-core` is checked out at `551ec9f`, while `.gitmodules` URL is set to `git@jiigle.dev:sit/bsuir-core.git` (ready for remote once pushed).
- Reference project (read-only): `/home/chibixar/Documents/Arkadz/BSUIR/slav_typst/pohll-courceproject-3sem-a64bd3d4`.

## Build & Verify Commands

- C++ build & run:
  ```bash
  cd /home/chibixar/Documents/Arkadz/BSUIR/2/PNAYAVU/KURSACH
  cmake -S . -B build && cmake --build build
  ./build/shop data
  ```
  (Note: running `./build/shop data` appends to `data/logs.txt`; revert with `git checkout -- data/logs.txt` after test runs.)
- Typst compile:
  ```bash
  cd /home/chibixar/Documents/Arkadz/BSUIR/2/PNAYAVU/KURSACH
  typst compile main.typ main.pdf
  ```
- Environment note: `/home/chibixar/Documents` is on a mount not visible inside the default terminal sandbox; shell commands touching this path require `BypassSandbox: true`, while file tools (`read_file`/`edit_file`/`write_file`) work directly.

## Key Design Decisions & Fixes Already Applied

1. **Drawing font**: `bsuir-core` defaults `drawing-sheet` to `"Arial"`, which falls back on Linux. Always pass `font: "GOST type A"` to `drawing-sheet` and `vedomost` (matches reference PDF `GOSTTypeA` and renders Belarusian `і`, `ў` cleanly).
2. **Appendix layout**: Every graphical appendix (`А`, `Б`, `В`) has a standalone A4 separator page (`#appendix[...]`) BEFORE `#course-drawing(...)`, followed by the clean A2/A3 drawing sheet with stamp (`ПД1`, `ПД2`, `ПД3`). `Ведамасць дакументаў` (`Д1`) sits at the end via `#vedomost(...)`.
3. **Class diagram (`drawings/classes.typ`)**: Full 29-type GOST UML diagram covering all classes, structs (`InventoryException`, `FileException`, `ValidationException`, `NotFoundException`, `EndOfInput`, `SkuRecord`, `CategoryInfo`, `Node`), nested iterator (`BasicIterator<U>`), and `«enumeration»` boxes (`Department`, `SortKey`, `Role`), with abstract italic `Component` / `PeripheralDevice` / `InternalHardware` / `Command`, inheritance + composition + association + dependency arrows, `Node` self-association loop, 0 crossings, 0 overlaps, A2 landscape at `scale: 84%`.
4. **Flowcharts (`drawings/sorted-flow.json`, `drawings/remove-node-flow.json`)**: Rendered 1:1 in `GOST type A` via `drawings/flowchart-renderer.typ` on `bsuir-core/src/block-schemes/lib.typ` locked onto `drawing-sheet(..., grid: true, grid-cols: 10, grid-rows: 11, grid-subrows: false, grid-row-align: "center", grid-origin-align: true, lit: [Т])`. Both `ПД2` (`InventoryManager::sorted` + `sort_own`) and `ПД3` (`BinaryTree::removeNode`) are on A3 landscape with `10 × 11` grid (`36 × 18 mm`, `unit: 18mm`, `01`–`10` × `A`–`L`, `7.8pt` text, `7pt` GOST zone badges on every block, 0 connectors, 0 crossings, 0 overlaps, ~85–90% fill).
5. **Typography & layout**:
   - `Уводзіны`: 1 page (p. 5); `1 Агляд літаратуры`: 2 pages (pp. 6--7).
   - `ЗМЕСТ`: `show outline.entry` sets `grid(align: left + bottom)` so top-level numbers align with headings.
   - Section 2 tables: `figure(table(...))` directly with `breakable: false` for short tables so none split across pages.
   - Section 3.2: variable items have no leading `-- ` list bullets (`item -- ...`).
   - Section 4: 5 real terminal PNG screenshots in `images/` (`01_main_menu.png` .. `05_add_undo.png`).

## Open / Next Items (for Student or Next Session)

- Push `feat/i18n-be` in `slav_typst/bsuir-core` and merge to `main` (then update submodule pointer if merge creates a new commit).
- Push `KURSACH` `main` branch when satisfied.
- Final proofread of `main.pdf` (80 pages, full listing of all 24 `src/*.{h,tpp,cpp}` files at `10pt` with Belarusian comments) before printing/defense.
## Update 2026-12-13 (review feedback)
- Redo added: InventoryManager::redo(), стэк redo_ (ачышчаецца ў push_done), меню: 10 = Redo, 11 = Save, MENU_MAX = 11.
- Report: на тытуле «Студэнт гр. 550503» злева; крокі алгарытмаў -- «Крок N.» з аб'ектам першым; 2.3 -- клас -> палі -> метады (пустыя дужкі); у 2.1 лістынг tree.h (BinaryTree) замест VectorContainer; у заключэнні сістэмныя патрабаванні.
- Дыяграма класаў -- без сеткі; схемы алгарытмаў -- з сеткай.
- Screenshots updated (`images/01_main_menu.png`, `images/05_add_undo.png` with Undo+Redo, new `images/06_attr_filter.png`); `04-results.typ` updated; `main.pdf` is 91 pages.
- Template `Menu<Context>` added in `src/Menu.h`, wired in `src/main.cpp`, added to `drawings/classes.typ`, `listings.typ`, and section 2.3.4; `cli::print_menu` removed.
- Zone grid axes in `bsuir-core/src/drawing-sheet.typ` updated to thicker line (`1.2mm`) with outward-only ticks (`tick-in: 0mm`, `tick-out: 2.5mm`).
- `main.typ`: added `#include "task-sheet.typ"` between title page and ЗМЕСТ (pages 2–3, unnumbered); added zero-width break opportunities in long identifiers to eliminate stretched spaces in justified prose. `main.pdf` is now 88 pages.
- Combined attribute filtering `InventoryManager::filter_by_attributes(...)` added (category, manufacturer, price range, min quantity, peripheral connection interface, internal max TDP), wired as option 5 in `cli::show_filter_menu`, added to `drawings/classes.typ` and section 2.3.3.
- Section 2.2 rewritten to describe UML notation, all 5 type groups, auxiliary structs/enums, and UML relationships.
- Section 3.2: `#show enum` moved above `InventoryManager::add` so both `add` and `save_all` use `Крок N.`. `main.pdf` is now 90 pages.
- PD3 flowchart replaced: `BinaryTree::removeNode` archived to `archive/drawings/`, replaced with `InventoryManager::load_all()` (`drawings/load-all-flow.json`, `drawings/load-all-flow.typ`, 22 GOST blocks, ~85% A3, 0 crossings/overlaps). Updated `05-appendices.typ`, `03-program-modules.typ`, `task-sheet.typ`, `main.typ`, `main.pdf`.
