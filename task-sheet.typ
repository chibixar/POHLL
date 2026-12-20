// ==========================================
// ЛІСТ ЗАДАННЯ (форма -- Дадатак Б Палажэння аб курсавым праектаванні БДУІР)
// Асобны дакумент: typst compile task-sheet.typ task-sheet.pdf
// ==========================================

#set page(paper: "a4", margin: (left: 30mm, right: 15mm, top: 20mm, bottom: 20mm), footer: none)
#set text(font: "Times New Roman", size: 14pt, lang: "be", overhang: false)

#let task = (
  faculty: "камп'ютарных сістэм і сетак",
  year: "2026",
  student: "Мінкевічу А. С.",
  student-short: "А. С. Мінкевіч",
  topic: "Інфармацыйная сістэма па продажы камп'ютарных камплектуючых",
  deadline: "15 снежня 2026 г.",
  source-data: [
    Аперацыйная сістэма Linux, кампілятар GCC (стандарт C++17), сістэма зборкі CMake,
    асяроддзе распрацоўкі Visual Studio Code. Звязаныя тэкставыя файлы каталога:
    categories.txt, mice.txt, keyboards.txt, monitors.txt, processors.txt, ram.txt;
    выхадныя файлы: #text("inventory_report.txt") і logs.txt.
  ],
  contents: (
    (0, [Ліст задання]),
    (0, [Змест]),
    (0, [Уводзіны]),
    (0, [1\. Агляд літаратуры]),
    (1, [1.1. Агляд аналагаў]),
    (1, [1.2. Агляд інфармацыйных тэхналогій]),
    (1, [1.3. Пастаноўка задачы]),
    (0, [2\. Функцыянальнае праектаванне]),
    (1, [2.1. Структура ўваходных і выходных даных]),
    (1, [2.2. Распрацоўка дыяграмы класаў]),
    (1, [2.3. Апісанне класаў]),
    (0, [3\. Распрацоўка праграмных модуляў]),
    (1, [3.1. Распрацоўка схем алгарытмаў (два найбольш важных метады)]),
    (1, [3.2. Распрацоўка алгарытмаў (апісанне алгарытмаў па кроках, для двух метадаў)]),
    (0, [4\. Вынікі працы праграмы]),
    (0, [5\. Заключэнне]),
    (0, [6\. Спіс выкарыстаных крыніц]),
    (0, [7\. Дадаткі]),
  ),
  graphics: (
    [Дыяграма класаў (А2).],
    [Схема алгарытму сартавання каталога InventoryManager::sorted (А3).],
    [Схема алгарытму загрузкі каталога #text("InventoryManager::load_all") (А3).],
  ),
  consultant: "А. М. Кавальчук",
  issue-date: "15.09.2026 г.",
  schedule: (
    ([Выбар задання. Распрацоўка зместу тлумачальнай запіскі. Пералік графічнага матэрыялу], [да 01.10.2026], [5 %]),
    ([Раздзел 1], [да 01.10.2026], [15 %]),
    ([Раздзелы 2, 3], [да 01.11.2026], [20 %]),
    ([Раздзел 4], [да 01.12.2026], [40 %]),
    ([Раздзел 5], [да 01.12.2026], [5 %]),
    ([Раздзел 6], [да 11.12.2026], [5 %]),
    ([Афармленне тлумачальнай запіскі і графічнага матэрыялу], [да 15.12.2026], [10 %]),
  ),
  defense: "з 21.12 па 28.12.2026 г.",
  manager: "А. М. Кавальчук",
)

#let fill-line = box(width: 1fr, outset: (bottom: 2pt), stroke: (bottom: 0.5pt))[]
#let field(body) = [#underline(offset: 2pt, stroke: 0.5pt, evade: false, emph(body))#fill-line]
#let caption-under(body) = text(size: 9pt, body)
#let item(n, body) = block(above: 1em, grid(columns: (1.2em, 1fr), [#n.], body))
#let sign-row(left, right, hint) = grid(
  columns: (auto, 1fr, auto),
  column-gutter: 0.6em,
  row-gutter: 0.25em,
  align: bottom,
  left, box(width: 100%, stroke: (bottom: 0.5pt))[#v(1em)], right,
  [], align(center, caption-under(hint)), [],
)

#[
  #set page(footer: none)
  #set par(first-line-indent: 0pt, justify: false, leading: 0.6em, spacing: 0.6em)
  #set text(size: 14pt)

  #align(center)[
    Установа адукацыі \
    «Беларускі дзяржаўны ўніверсітэт інфарматыкі \
    і радыёэлектронікі»
    #v(0.4em)
    Факультэт #task.faculty
  ]

  #v(0.4em)
  #align(right, block(width: 7cm, align(left)[
    ЗАЦВЯРДЖАЮ \
    Загадчык кафедры
    #v(0.8em)
    #line(length: 100%, stroke: 0.5pt)
    #v(-0.5em)
    #align(center, caption-under[(подпіс)])
    #v(0.3em)
    «#box(width: 1.2cm, stroke: (bottom: 0.5pt))[]»
    #box(width: 3.2cm, stroke: (bottom: 0.5pt))[] #task.year г.
  ]))

  #v(0.6em)
  #align(center)[
    *ЗАДАННЕ* \
    па курсавым праектаванні
  ]
  #v(0.5em)

  Студэнту #field(task.student)

  #item(1)[Тэма працы #field(task.topic)]
  #item(2)[Тэрмін здачы студэнтам скончанай працы #field(task.deadline)]
  #item(3)[Зыходныя даныя да працы #field(task.source-data)]
  #item(4)[
    Змест разлікова-тлумачальнай запіскі (пералік пытанняў, якія падлягаюць распрацоўцы):
    #block(above: 0.25em, inset: (left: 0.5em))[
      #set par(leading: 0.32em, spacing: 0pt)
      #context {
        let sub-indent = measure(emph[1. ]).width
        stack(
          spacing: 0.22em,
          ..task.contents.enumerate().map(((i, (level, it))) => {
            let prev = if i > 0 { task.contents.at(i - 1).at(0) } else { 0 }
            let top-pad = if level == 1 and prev == 0 { 0.2em }
              else if level == 0 and i >= 12 { 0.2em }
              else { 0pt }
            pad(top: top-pad, left: level * sub-indent,
              underline(offset: 2pt, stroke: 0.5pt, evade: false, emph(it)))
          }),
        )
      }
    ]
  ]

  #item(5)[
    Пералік графічнага матэрыялу (з дакладным абазначэннем абавязковых чарцяжоў і графікаў):
    #block(above: 0.6em, stack(
      spacing: 0.3em,
      ..task.graphics.enumerate().map(((i, it)) => pad(left: 0.5em, field[#(i + 1). #it])),
    ))
  ]
  #item(6)[Кансультант па працы (з абазначэннем раздзелаў працы) #field(box(task.consultant))]
  #item(7)[Дата выдачы задання #field(task.issue-date)]
  #item(8)[
    Каляндарны графік выканання працы на ўвесь перыяд праектавання (з абазначэннем тэрмінаў выканання і працаёмкасці асобных этапаў):
    #block(above: 0.8em, table(
      columns: (1fr, auto, auto),
      stroke: 0.5pt,
      inset: (x: 0.4em, y: 0.2em),
      align: (left + horizon, center + horizon, center + horizon),
      table.header([*Этап*], [*Тэрмін*], [*Аб'ём*]),
      ..task.schedule.map(((stage, date, share)) => (emph(stage), emph(date), emph(share))).flatten(),
    ))
    #v(0.4em)
    Абарона курсавога праекта #field(task.defense)
  ]

  #v(1.5em)
  #sign-row([КІРАЎНІК], task.manager, [(подпіс)])
  #v(1.2em)
  #sign-row([Заданне прыняў да выканання], task.student-short, [(дата і подпіс студэнта)])
]
