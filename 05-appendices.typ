#import "bsuir-core/lib.typ": appendices, appendix, drawing-sheet, vedomost, vedomost-section
#import "drawings/classes.typ": diagram
#import "drawings/load-all-flow.typ": load-all-flow
#import "drawings/remove-node-flow.typ": remove-node-flow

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
  paper: "a1",
  flipped: true,
  doc-code: [БДУІР КР 6-05-0611-05 316 ПД1],
  title: [Дыяграма класаў],
)[
  #align(center + horizon, diagram(scale: 118%))
]

// === ДАДАТАК Б ===
#appendix[Схема алгарытму загрузкі каталога] <app-load-all-flow>

#course-drawing(
  paper: "a2",
  grid: true,
  grid-step: (62mm, 33mm),
  grid-subrows: false,
  grid-row-align: "center",
  grid-origin-align: true,
  doc-code: [БДУІР КР 6-05-0611-05 316 ПД2],
  title: [Схема алгарытму загрузкі каталога],
)[
  #load-all-flow()
]

// === ДАДАТАК В ===
#appendix[Схема алгарытму выдалення вузла дрэва] <app-remove-node-flow>

#course-drawing(
  paper: "a3",
  grid: true,
  grid-step: (63mm, 26.8mm),
  grid-subrows: false,
  grid-row-align: "center",
  grid-origin-align: true,
  doc-code: [БДУІР КР 6-05-0611-05 316 ПД3],
  title: [Схема алгарытму выдалення вузла дрэва],
)[
  #remove-node-flow()
]

// === ДАДАТАК Г ===
#appendix[Лістынг праграмы] <app-listing>

#include "listings.typ"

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
    ([БДУІР КР 6-05-0611-05 316 ПД1], [Дыяграма класаў], [А1]),
    ([], [], []),
    ([БДУІР КР 6-05-0611-05 316 ПД2], [Схема алгарытму метаду load_all], [А2]),
    ([], [], []),
    ([БДУІР КР 6-05-0611-05 316 ПД3], [Схема алгарытму метаду removeNode], [А3]),
    ([], [], []),
    vedomost-section[Тэкставыя дакументы],
    ([], [], []),
    ([БДУІР КР 6-05-0611-05 316 ПЗ], [Інфармацыйная сістэма па продажы], [#context [#counter(page).final().first() с.]]),
    ([], [камп'ютарных камплектуючых.], []),
    ([], [Тлумачальная запіска], []),
  ),
)
