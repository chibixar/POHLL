# Report and Typst guide (KURSACH)

## Assignment

«Інфармацыйная сістэма па продажы камп'ютарных камплектуючых», semester 3 of «Праграмаванне на мовах высокага ўзроўню» at БДУІР, ФКСіС, кафедра ЭВМ. Student Мінкевіч А. С., group **550503**. Supervisor and consultant А. М. Кавальчук. Document code: `БДУІР КР 6-05-0611-05 315 ПЗ` (drawings `ПД1`--`ПД3`, document list `Д1`).

## Page budget & structure

- Page 1: Title page (`title.typ`, `lang: "be"`).
- Pages 2--3: Assignment sheet (`task-sheet.typ`, fits exactly 2 pages, 7-row 100% schedule, defense dates).
- Page 4: `ЗМЕСТ` (no page number; `show outline.entry` sets `grid(align: left + bottom)` so section digits align with titles).
- Page 5: `Уводзіны` (1 page).
- Pages 6--7: `1 Агляд літаратуры` (2 pages: 1.1, 1.2, 1.3; cites all 9 keys in `refs.yml`).
- Pages 8--11: `2 Функцыянальнае праектаванне` (2.1 with 8 unbreakable `file-table` tables, 2.2, 2.3).
- Pages 12--14: `3 Распрацоўка праграмных модуляў` (3.1 flowcharts, 3.2 stepwise algorithms without leading dashes on variable items).
- Pages 15--19: `4 Вынікі працы праграмы` (5 console screenshots in `images/`, `Малюнак 4.1`--`4.5`).
- Page 20: `Заключэнне`.
- Page 21: `Спіс выкарыстаных крыніц` (`refs.yml` via Belarusian CSL).
- Pages 22--80: `05-appendices.typ`:
  - A4 cover sheet (`#appendix[...]`) BEFORE each drawing sheet (`#course-drawing(...)`), followed by the clean drawing sheet with `font: "GOST type A"`.
  - Appendix Г: `listings.typ` reading all 24 files in `src/` (`*.h`, `*.tpp`, `*.cpp`) at `10pt`.
  - Final page: `#vedomost(...)` from `bsuir-core` (GOST 2.104 Form 2, 40 mm stamp, `GOST type A`).

## Writing and Typst conventions

- Language: Belarusian (`lang: "be"`).
- Normal typeface (Times New Roman 14 pt) for data types and identifiers -- no Typst backticks in prose. Wrap identifiers with underscores/angle brackets in `#text("...")` so Typst does not treat `_` as italics or `<...>` as labels.
- Tables in 2.1 must pass `table(...)` directly into `figure(...)` so `bsuir-core` recognizes them; short tables use `breakable: false` to avoid awkward page splits.
- Drawing sheets and `vedomost` use `font: "GOST type A"` (system-installed, supports Belarusian `і` and `ў`).
- Flowcharts: ГОСТ 19.701-90 via `drawings/flowchart-renderer.typ` + `bsuir-core/src/block-schemes/lib.typ`, exact grid alignment (`colStep = 2 * unit = 36mm`, `rowStep = unit = 18mm`, `10 × 11` cells on A3 landscape), automatic GOST zone badges (`A04`..`L08`) on every block, 0 connectors, 0 crossings, 0 overlaps, comments capitalized and period-terminated.
- Class diagram (`drawings/classes.typ`): hand-crafted GOST UML on A2 landscape (`scale: 84%`) covering all 29 program types (classes, structs, nested `Node` and `BasicIterator<U>`, and `«enumeration»` boxes), abstract italic `Component`/`PeripheralDevice`/`InternalHardware`/`Command`, orthogonal inheritance/composition/association/dependency arrows, `Node` self-association loop (0 crossings, 0 overlaps).
