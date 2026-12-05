# Report and Typst guide (KURSACH)

## Assignment

«Інфармацыйная сістэма па продажы камп'ютарных камплектуючых», semester 3 of «Праграмаванне на мовах высокага ўзроўню» at БДУІР, ФКСіС, кафедра ЭВМ. Student Мінкевіч А. С., group **550503**. Supervisor and consultant А. М. Кавальчук. Document code: `БДУІР КР 6-05-0611-05 316 ПЗ`.

- `task/Заданне_на_курсавую_працу.docx` governs the report structure.
- СТП 01-2024 governs formatting.

## Structure

- Title page (`title.typ` using `title-page` from `bsuir-core` with `lang: "be"`).
- Assignment sheet (`task-sheet.typ`, Belarusian, fits cleanly on 2 pages without footer).
- Contents (`ЗМЕСТ`, no page number).
- Introduction (`Уводзіны`).
- `01-literature-review.typ`:
  - `1 Агляд літаратуры` (1.1 Агляд аналагаў, 1.2 Агляд інфармацыйных тэхналогій, 1.3 Пастаноўка задачы).
- `02-functional-design.typ`:
  - `2 Функцыянальнае праектаванне` (2.1 Структура ўваходных і выходных даных, 2.2 Распрацоўка дыяграмы класаў, 2.3 Апісанне класаў).
- `03-program-modules.typ`:
  - `3 Распрацоўка праграмных модуляў` (3.1 Распрацоўка схем алгарытмаў, 3.2 Распрацоўка алгарытмаў).
- `04-results.typ`:
  - `4 Вынікі працы праграмы` (plus Кіраўніцтва карыстальніка / Заключэнне).
- Bibliography (`refs.yml` via `bsuir-core` CSL, Belarusian locale).
- `05-appendices.typ`:
  - Appendix А: Class diagram (A1 landscape, `drawing-sheet`).
  - Appendix Б: Flowchart of `InventoryManager::load_all` (A2 portrait, `drawing-sheet`).
  - Appendix В: Flowchart of `BinaryTree::removeNode` (A2 portrait, `drawing-sheet`).
  - Appendix Г: Program listing (`listings.typ` reading `src/`).

## Writing and formatting

- Language: Belarusian (`lang: "be"`).
- Normal document typeface (Times New Roman 14 pt) for data types and identifiers -- no Typst backticks in prose.
- A4, 30 mm left, 15 mm right, 20 mm top/bottom, 1.25 cm paragraph indent, 18 pt line step (`stp.with(lang: "be", line-spacing: 18pt)`).
- Simple lists use `-`, complex numbered lists use `+` (STP rules after `stp`).
- Automatic references everywhere: `@key` for sources (`refs.yml`), `@tab-...`, `@fig-...`, `@app-...`.
- Appendix letters follow СТП (Russian alphabet excluding Ё, З, Й, О, Ч, Ь, Ъ, Ы), with Belarusian words («ДАДАТАК», «абавязковае»).
- Appendix drawings have no figure captions beneath them.
- Flowcharts: ГОСТ 19.701-90 via `bsuir-core/src/block-schemes/lib.typ`, fixed symbol sizes (40x20 mm, terminal 40x10 mm, connector 10 mm), at most one pair of same-letter connectors per flowchart.
