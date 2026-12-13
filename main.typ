#import "bsuir-core/lib.typ": no-page-number, stp
#import "title.typ": course-project-title

#set page(margin: (left: 30mm, right: 15mm, top: 20mm, bottom: 20mm))
#set text(font: "Times New Roman", size: 14pt, lang: "be", overhang: false)
#set par(leading: 8.3pt, spacing: 8.3pt, justify: true)
#show math.equation: set text(font: "STIX Two Math", size: 14pt)

#course-project-title()

#include "task-sheet.typ"

#show math.equation: it => {
  show ".": ","
  if it.block { pad(y: 0.5em, it) } else { it }
}

#set math.equation(numbering: none)
// Крок радкоў для тэксту і простых пералічэнняў.
#let stp-line-step = 18pt

// ==========================================
// ТЭКСТ КУРСАВОЙ ПРАЦЫ
// ==========================================

#show: stp.with(lang: "be", line-spacing: 18pt)

// Доўгія ідэнтыфікатары (CamelCase, snake_case, a::b, шаблонныя тыпы) атрымліваюць
// месцы пераносу, каб радкі з імі не расцягваліся прабеламі пры выраўноўванні па шырыні.
#show regex("[A-Za-z_][A-Za-z0-9_:<>&()]{5,}"): it => {
  it.text
    .replace(regex("(_+|::|<)([A-Za-z0-9])"), m => m.captures.at(0) + "\u{200B}" + m.captures.at(1))
    .replace(regex("([a-z0-9])([A-Z])"), m => m.captures.at(0) + "\u{200B}" + m.captures.at(1))
}

// ====================================================
// АЎТАМАТЫЧНАЯ ПУНКТУАЦЫЯ ДЛЯ СПІСАЎ (СТП 01-2024)
// ====================================================

#show list: it => {
  set par(first-line-indent: (amount: 1.25cm, all: true), spacing: stp-line-step - 14pt)
  for (i, item) in it.children.enumerate() {
    let delim = if i == it.children.len() - 1 [.] else [;]
    par()[-- #item.body#delim]
  }
}

#show enum: it => {
  let start = if it.start == auto { 1 } else { it.start }
  for (i, item) in it.children.enumerate() {
    let n = if item.number in (auto, none) { start + i } else { item.number }
    par(first-line-indent: (amount: 1.25cm, all: true))[#n. #item.body]
  }
}

#no-page-number()
#heading(numbering: none, outlined: false)[ЗМЕСТ]
#{
  show outline.entry: it => {
    if it.element.has("label") and it.element.label == <app-remove-node-flow> {
      set grid(align: left + top)
      show "Дадатак В": pad(top: 1.8pt)[Дадатак В]
      it
    } else {
      set grid(align: left + bottom)
      it
    }
  }
  outline(title: none, depth: 2, indent: auto)
}

= Уводзіны

Развіццё інфармацыйных тэхналогій абумоўлівае стабільны попыт на персанальныя камп'ютары, сервернае абсталяванне і асобныя камплектуючыя: працэсары, відэакарты, аператыўную памяць, назапашвальнікі і перыферыйныя прылады. Рынак камплектуючых адрозніваецца вялікай колькасцю найменняў і разнастайнасцю тэхнічных характарыстык, таму ручны ўлік або выкарыстанне звычайных электронных табліц вядзе да памылак у наменклатуры і страты актуальных звестак аб рэштках на складзе.

Актуальнасць тэмы абумоўлена неабходнасцю аўтаматызацыі продажу і ўліку камп'ютарных камплектуючых праз лакальную інфармацыйную сістэму, якая структуравана захоўвае каталог, забяспечвае хуткі пошук, фільтрацыю і кантроль складскіх рэшткаў.

Мэтай курсавой працы з'яўляецца праектаванне і распрацоўка інфармацыйнай сістэмы па продажы камп'ютарных камплектуючых на мове C++ з выкарыстаннем аб'ектна-арыентаванага падыходу.

Для дасягнення пастаўленай мэты неабходна вырашыць наступныя задачы:
- прааналізаваць прадметную вобласць і існуючыя сістэмы-аналогі, абгрунтаваць выбар тэхналогій
- спраектаваць іерархію класаў для розных тыпаў камплектуючых (не менш за тры ўзроўні наследавання)
- рэалізаваць уласны шаблонны кантэйнер з ітэратарам, бінарнае дрэва пошуку і ўласныя алгарытмы
- распрацаваць функцыі дадання, рэдагавання, выдалення, пошуку, сартавання, справаздачнасці і адмены дзеянняў (Undo)
- забяспечыць апрацоўку выключных сітуацый, журналіраванне і правесці тэсціраванне праграмы

#include "01-literature-review.typ"

#include "02-functional-design.typ"

#include "03-program-modules.typ"

#include "04-results.typ"

#bibliography("refs.yml")

#include "05-appendices.typ"
