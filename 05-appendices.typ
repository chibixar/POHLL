#import "bsuir-core/lib.typ": appendices, appendix, drawing-sheet, vedomost, vedomost-section
#import "drawings/classes.typ": diagram
#import "drawings/sorted-flow.typ": sorted-flow
#import "drawings/load-all-flow.typ": load-all-flow

#show: appendices

#let course-drawing = drawing-sheet.with(
  lang: "be",
  font: "GOST type A",
  author: [Мінкевіч],
  reviewer: [Кавальчук],
  group: [ЭВМ, гр. 550503],
  lit: [Т],
)

// === ДАДАТАК А ===
#appendix[Дыяграма класаў] <app-class-diagram>

#course-drawing(
  paper: "a2",
  flipped: true,
  doc-code: [БДУІР КР 6-05-0611-05 316 ПД1],
  title: [Дыяграма класаў],
)[
  #align(center + horizon, diagram(scale: 84%))
]

// === ДАДАТАК Б ===
#appendix[Схема алгарытму сартавання каталога InventoryManager::sorted] <app-sorted-flow>

#course-drawing(
  paper: "a3",
  flipped: true,
  grid: true,
  grid-step: (36mm, 18mm),
  grid-cols: 10,
  grid-rows: 11,
  grid-subrows: false,
  grid-row-align: "center",
  grid-origin-align: true,
  doc-code: [БДУІР КР 6-05-0611-05 316 ПД2],
  title: [Схема алгарытму сартавання каталога \ InventoryManager::sorted],
)[
  #sorted-flow()
]

// === ДАДАТАК В ===
#appendix[Схема алгарытму загрузкі каталога #text("InventoryManager::load_all")] <app-load-all-flow>

#course-drawing(
  paper: "a3",
  flipped: true,
  grid: true,
  grid-step: (36mm, 18mm),
  grid-cols: 10,
  grid-rows: 11,
  grid-subrows: false,
  grid-row-align: "center",
  grid-origin-align: true,
  doc-code: [БДУІР КР 6-05-0611-05 316 ПД3],
  title: [Схема алгарытму загрузкі каталога \ #text("InventoryManager::load_all")],
)[
  #load-all-flow()
]

// === ДАДАТАК Г ===
// Двухбаковы друк лістынга (па доўгім краі): 30 мм да пераплёту, 15 мм звонку.
// Лістынг пачынаецца на цотнай старонцы (36), таму binding: right дае 30 мм злева
// на ліцавых старонках лістынга і 30 мм справа на адваротных.
#[
  #set page(
    binding: left,
    margin: (inside: 30mm, outside: 15mm, top: 20mm, bottom: 20mm),
    footer: context {
      let p = here().page()
      let start = query(<app-listing>).first().location().page()
      align(if calc.even(p - start) { right } else { left }, counter(page).display())
    },
  )
  #appendix[Лістынг праграмы] <app-listing>

  #include "listings.typ"
]

// === ВЕДАМАСЦЬ ДАКУМЕНТАЎ ===
#vedomost(
  lang: "be",
  font: "GOST type A",
  doc-code: [БДУІР КР 6-05-0611-05 316 Д1],
  author: [Мінкевіч],
  reviewer: [Кавальчук],
  group: [ЭВМ, гр. 550503],
  lit: "Т",
  rows: (
    ([], [], []),
    vedomost-section[Графічныя дакументы],
    ([], [], []),
    ([БДУІР КР 6-05-0611-05 316 ПД1], [Дыяграма класаў], [А2]),
    ([], [], []),
    ([БДУІР КР 6-05-0611-05 316 ПД2], [Схема алгарытму сартавання каталога], [А3]),
    ([], [InventoryManager::sorted], []),
    ([], [], []),
    ([БДУІР КР 6-05-0611-05 316 ПД3], [Схема алгарытму загрузкі каталога], [А3]),
    ([], [#text("InventoryManager::load_all")], []),
    ([], [], []),
    vedomost-section[Тэкставыя дакументы],
    ([], [], []),
    ([БДУІР КР 6-05-0611-05 316 ПЗ], [Інфармацыйная сістэма па продажы], [#context [#counter(page).final().first() с.]]),
    ([], [камп'ютарных камплектуючых.], []),
    ([], [Тлумачальная запіска], []),
  ),
)
