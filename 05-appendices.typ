#import "bsuir-core/lib.typ": appendices, appendix, drawing-sheet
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
  doc-code: [БДУІР КР 6-05-0611-05 316 ПЗ],
)

#course-drawing(paper: "a1", flipped: true, title: [Дыяграма класаў])[
  #appendix[Дыяграма класаў] <app-class-diagram>
  #align(center, diagram(scale: 118%))
]

#course-drawing(paper: "a2", title: [Схема алгарытму загрузкі каталога])[
  #appendix[Схема алгарытму загрузкі каталога] <app-load-all-flow>
  #align(center, scale(100%, reflow: true, load-all-flow()))
]

#course-drawing(paper: "a2", title: [Схема алгарытму выдалення вузла дрэва])[
  #appendix[Схема алгарытму выдалення вузла дрэва] <app-remove-node-flow>
  #align(center, scale(140%, reflow: true, remove-node-flow()))
]

#appendix[Лістынг праграмы] <app-listing>

#include "listings.typ"
