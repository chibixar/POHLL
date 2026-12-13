#import "bsuir-core/lib.typ": title-page

#let course-project-title() = title-page(
  kind: "course-project",
  lang: "be",
  institution: (
    "Установа адукацыі",
    "«Беларускі дзяржаўны ўніверсітэт\nінфарматыкі і радыёэлектронікі»",
  ),
  faculty: "Факультэт камп'ютарных сістэм і сетак",
  department: "Кафедра электронных вылічальных машын",
  header-rows: ((grid.cell(colspan: 2)[Дысцыпліна: Праграмаванне на мовах высокага ўзроўню],),),
  admission: none,
  work: none,
  topic: [Інфармацыйная сістэма па продажы \ камп'ютарных камплектуючых],
  code: "БДУІР КР 6-05-0611-05 315 ПЗ",
  signatures: (
    ([Студэнт гр. 550503], [А. С. Мінкевіч]),
    ([Кіраўнік], [А. М. Кавальчук]),
  ),
  city: "МІНСК",
  year: "2026",
)
