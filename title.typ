#import "bsuir-core/lib.typ": no-page-number

#let course-project-title() = {
  no-page-number()
  block(width: 100%, height: 100%, breakable: false, {
    set par(first-line-indent: 0pt, justify: false, leading: 0.55em, spacing: 0.55em)
    set text(font: "Times New Roman", size: 14pt, lang: "be", hyphenate: false)

    // Шапка (па цэнтры)
    align(center)[
      Міністэрства адукацыі Рэспублікі Беларусь
      #v(0.8em)
      Установа адукацыі «Беларускі дзяржаўны ўніверсітэт \
      інфарматыкі і радыёэлектронікі»
    ]

    v(3.2em)

    // Факультэт, кафедра, дысцыпліна (па левым краі)
    align(left)[
      Факультэт камп'ютарных сістэм і сетак
      #v(1.1em)
      Кафедра электронных вылічальных машын
      #v(1.1em)
      Дысцыпліна: Праграмаванне на мовах высокага ўзроўню
    ]

    v(3.8em)

    // Назва дакумента і тэма (па цэнтры)
    align(center)[
      ТЛУМАЧАЛЬНАЯ ЗАПІСКА \
      да курсавога праекта \
      на тэму
      #v(1.2em)
      ІНФАРМАЦЫЙНАЯ СІСТЭМА ПА ПРОДАЖЫ \
      КАМП'ЮТАРНЫХ КАМПЛЕКТУЮЧЫХ
      #v(1.2em)
      БДУІР КР 6-05-0611-05 316 ПЗ
    ]

    v(1fr)

    // Студэнт і кіраўнік (блок справа)
    align(right, block(width: 48%, align(left)[
      Студэнт: #h(0.4em) гр. 550503 Мінкевіч А. С.
      #v(2.2em)
      Кіраўнік: #h(0.4em) старшы выкладчык \
      Кавальчук А. М.
    ]))

    v(1fr)
    align(center)[МІНСК 2026]
  })
  pagebreak(weak: true)
}
