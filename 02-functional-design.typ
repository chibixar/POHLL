// Дапаможная функцыя: табліца-макет файла (кароткія табліцы не разрываюцца
// паміж старонкамі; bsuir-core апрацоўвае figure(table(...)) напрамую).
#show figure.where(kind: table): set block(breakable: false)

#let file-table(caption, cols, head, left-cols: (), size: 9.5pt, ..rows) = figure(
  table(
    columns: cols,
    inset: (x: 4pt, y: 4.5pt),
    stroke: 0.5pt,
    align: (col, row) => if row == 0 or not left-cols.contains(col) { center + horizon } else { left + horizon },
    table.header(repeat: true, ..head.map(h => text(size: size, hyphenate: false)[*#h*])),
    ..rows.pos().map(r => text(size: size, r))
  ),
  caption: caption,
  kind: table,
)

= Функцыянальнае праектаванне

== Структура ўваходных і выходных даных

У дадзеным падраздзеле вызначаюцца крыніцы, фарматы і абмежаванні даных, якія выкарыстоўваюцца ў сістэме на этапах уводу, апрацоўкі і доўгатэрміновага захоўвання. Для дакладнай дэталізацыі фронт працы абмежаваны пяццю катэгорыямі камплектуючых (мышы, клавіятуры, маніторы, працэсары, аператыўная памяць).

У якасці асноўных структур для захоўвання даных прымяняюцца: глабальнае бінарнае дрэва пошуку #text("sku_tree_") тыпу #text("BinaryTree<SkuRecord>") для хуткай праверкі ўнікальнасці артыкулаў, дрэвы па катэгорыях #text("category_trees_") тыпу #text("std::map<int, BinaryTree<MetricRecord>>") для ўпарадкавання па ключавых характарыстыках кожнай катэгорыі, уласны дынамічны масіў #text("VectorContainer<std::unique_ptr<Component>>") для аб'ектаў каталога, стэкі #text("history_") і #text("redo_") тыпу #text("std::stack<std::unique_ptr<Command>>") для адмены і паўторнага выканання каманд і адлюстраванне катэгорый #text("std::map<int, CategoryInfo>").

Уваходныя даныя праграмы фарміруюцца з двух крыніц:

+ Карыстальніцкі ўвод з клавіятуры. Уключае выбар ролі і пунктаў дыялогавага меню (цэлыя лікі ў дыяпазоне ад #text("MENU_EXIT") да #text("MENU_MAX")), радковыя параметры тавару (артыкул да #text("ARTICLE_LEN") сімвалаў, найменне і вытворца да #text("NAME_LEN") сімвалаў; сімвал «;» забаронены, бо выкарыстоўваецца як раздзяляльнік палёў у файлах), лічбавыя параметры тавару (кошт у дыяпазоне ад #text("MIN_PRICE") да #text("MAX_PRICE"), колькасць на складзе ад #text("MIN_QUANTITY") да #text("MAX_QUANTITY") адзінак) і тэхнічныя характарыстыкі, якія залежаць ад тыпу камплектуючага: тып падключэння (USB, Wireless, HDMI, DisplayPort) для перыферыі, DPI для мышэй, тып пераключальнікаў для клавіятур, частата абнаўлення для манітораў, энергаспажыванне TDP для ўнутраных камплектуючых, тактавая частата для працэсараў, аб'ём для аператыўнай памяці.
+ Файлавы ўвод. Уключае файл categories.txt (спіс катэгорый тавараў і назвы звязаных з імі файлаў захоўвання) і файлы катэгорый: mice.txt, keyboards.txt, monitors.txt, processors.txt, ram.txt.

Палі ў радку файла раздзяляюцца сімвалам «;». Пры загрузцы кожны радок правяраецца: радкі з няпоўным наборам палёў, недапушчальнымі значэннямі або паўторным артыкулам прапускаюцца, а іх колькасць паведамляецца карыстальніку.

Выходнымі данымі сістэмы з'яўляюцца:
- экранны вывад: фарматаванае прадстаўленне каталога камплектуючых у выглядзе табліц з выраўнаванымі слупкамі (асобная табліца для кожнай катэгорыі)
- файлы катэгорый: захаванне абноўленай інфармацыі пры змяненні, даданні ці выдаленні запісаў
- файл #text("inventory_report.txt"): тэкставая табліца са справаздачай па складскіх рэштках і разлікам агульнага кошту тавараў
- файл logs.txt: даданне запісаў з фіксацыяй часу, ролі карыстальніка і выкананага дзеяння

Макеты і прыклады напаўнення файлаў інфармацыйнай сістэмы прыведзены ў табліцах @tab-categories -- @tab-logs.

#file-table(
  [Структура і прыклад напаўнення файла categories.txt],
  (0.7fr, 1.4fr, 1.3fr, 2.4fr),
  ("ID", "Назва катэгорыі", "Файл захоўвання", "Апісанне"),
  left-cols: (3,),
  size: 12pt,
  [1], [Мышы], [mice.txt], [Правадныя і бесправадныя мышы],
  [2], [Клавіятуры], [keyboards.txt], [Механічныя і мембранныя клавіятуры],
  [3], [Маніторы], [monitors.txt], [Дысплеі розных дыяганаляў і частот],
  [4], [Працэсары], [processors.txt], [Цэнтральныя працэсары (CPU) для ПК],
  [5], [Аператыўная памяць], [ram.txt], [Модулі аператыўнай памяці],
) <tab-categories>

#file-table(
  [Структура і прыклад напаўнення файла mice.txt],
  (0.5fr, 0.95fr, 1.55fr, 1.05fr, 0.85fr, 1.15fr, 1.2fr, 0.8fr),
  ("ID", "Артыкул", "Найменне", "Вытворца", "Кошт", "Колькасць", "Падключэнне", "DPI"),
  size: 9pt,
  [101], [M-001], [G Pro Wireless], [Logitech], [350.50], [15], [Wireless], [25600],
  [102], [M-002], [DeathAdder V2], [Razer], [180.00], [22], [USB], [20000],
  [103], [M-003], [Viper Mini], [Razer], [110.00], [30], [USB], [8500],
) <tab-mice>

#file-table(
  [Структура і прыклад напаўнення файла keyboards.txt],
  (0.5fr, 0.95fr, 1.45fr, 1.1fr, 0.85fr, 1.15fr, 1.15fr, 1.25fr),
  ("ID", "Артыкул", "Найменне", "Вытворца", "Кошт", "Колькасць", "Падключэнне", "Тып пераключ."),
  size: 9pt,
  [201], [K-012], [Apex Pro TKL], [SteelSeries], [600.00], [8], [USB], [Mechanical],
  [202], [K-013], [Alloy Origins], [HyperX], [310.00], [14], [USB], [Mechanical],
  [203], [K-014], [K120], [Logitech], [45.00], [50], [USB], [Membrane],
) <tab-keyboards>

#file-table(
  [Структура і прыклад напаўнення файла monitors.txt],
  (0.5fr, 0.95fr, 1.55fr, 1.05fr, 0.85fr, 1.15fr, 1.25fr, 1fr),
  ("ID", "Артыкул", "Найменне", "Вытворца", "Кошт", "Колькасць", "Падключэнне", "Частата (Гц)"),
  size: 9pt,
  [301], [MO-05], [UltraGear 27], [LG], [950.00], [5], [HDMI], [144],
  [302], [MO-06], [TUF Gaming VG249], [ASUS], [620.00], [11], [DisplayPort], [165],
  [303], [MO-07], [Odyssey G5], [Samsung], [830.00], [7], [HDMI], [144],
) <tab-monitors>

#file-table(
  [Структура і прыклад напаўнення файла processors.txt],
  (0.5fr, 0.95fr, 1.6fr, 0.95fr, 0.95fr, 1.15fr, 0.85fr, 1.1fr),
  ("ID", "Артыкул", "Найменне", "Вытворца", "Кошт", "Колькасць", "TDP (Вт)", "Частата (МГц)"),
  size: 9pt,
  [401], [CPU-9], [Ryzen 5 5600X], [AMD], [550.00], [20], [65], [3700],
  [402], [CPU-10], [Core i5-12400F], [Intel], [490.00], [18], [65], [2500],
  [403], [CPU-11], [Ryzen 7 5800X3D], [AMD], [1050.00], [6], [105], [3400],
) <tab-processors>

#file-table(
  [Структура і прыклад напаўнення файла ram.txt],
  (0.5fr, 0.95fr, 1.9fr, 0.95fr, 0.85fr, 1.15fr, 0.85fr, 1fr),
  ("ID", "Артыкул", "Найменне", "Вытворца", "Кошт", "Колькасць", "TDP (Вт)", "Аб'ём (ГБ)"),
  size: 9pt,
  [501], [RAM-1], [Vengeance LPX 16GB DDR4], [Corsair], [120.00], [25], [5], [16],
  [502], [RAM-2], [Fury Beast 32GB DDR5], [Kingston], [260.00], [12], [6], [32],
) <tab-ram>

#file-table(
  [Структура і прыклад напаўнення выходнага файла inventory_report.txt],
  (0.6fr, 1.1fr, 2.2fr, 1.5fr, 1.2fr, 1.5fr),
  ("№", "Артыкул", "Найменне тавару", "Вытворца", "Колькасць", "Агульны кошт"),
  left-cols: (2, 3),
  size: 10.5pt,
  [1], [M-001], [G Pro Wireless], [Logitech], [15], [5257.50],
  [2], [K-012], [Apex Pro TKL], [SteelSeries], [8], [4800.00],
  [3], [MO-05], [UltraGear 27], [LG], [5], [4750.00],
  [4], [CPU-9], [Ryzen 5 5600X], [AMD], [20], [11000.00],
) <tab-report>

#file-table(
  [Структура і прыклад напаўнення файла часопіса logs.txt],
  (1.3fr, 1.2fr, 2.8fr),
  ("Дата і час", "Роля", "Выкананае дзеянне"),
  left-cols: (2,),
  size: 12pt,
  [07.11.2026 18:30], [Сістэма], [Загрузка дадзеных з файлаў катэгорый],
  [07.11.2026 18:30], [Адміністратар], [Даданне RAM-9],
  [07.11.2026 18:31], [Адміністратар], [Адмена: Даданне RAM-9],
  [07.11.2026 18:32], [Карыстальнік], [Фарміраванне справаздачы inventory_report.txt],
) <tab-logs>

Асноўнай уласнай структурай даных, праз якую праграма правярае ўнікальнасць артыкулаў, выконвае хуткі пошук тавараў і візуалізуе індэксы катэгорый, з'яўляецца шаблоннае бінарнае дрэва пошуку BinaryTree, аб'яўленае ў загалоўкавым файле tree.h. Шаблон інстанцыюецца для двух тыпаў запісаў: SkuRecord (артыкул тавару і невалодаючы ўказальнік на аб'ект Component) для глабальнага індэкса па артыкуле і MetricRecord (лікавае значэнне ключавой характарыстыкі, тэкставы подпіс і артыкул для развязвання роўных значэнняў) для асобных дрэў па катэгорыях -- па DPI для мышэй, па кошце для клавіятур, па частаце абнаўлення для манітораў, па тактавай частаце для працэсараў і па аб'ёме для аператыўнай памяці. Дрэва падтрымлівае даданне і выдаленне значэння, пошук па ключы, вывад у выглядзе дрэва і ў выглядзе адсартаванага спіса, ачыстку, падлік вузлоў і праверку на пустату. Ніжэй прыведзены зыходны код загалоўкавага файла tree.h:

#let compact-indent(src) = src.split("\n").map(l => l.replace(regex("^(    )+"), m => "  " * calc.quo(m.text.len(), 4))).join("\n")

#block(width: 100%, breakable: true, above: 6pt, below: 6pt, {
  set par(first-line-indent: 0pt, justify: false, leading: 0.35em)
  show raw: set text(font: ("Consolas", "DejaVu Sans Mono", "Liberation Mono"), size: 11pt)
  raw(compact-indent(read("src/tree.h")), lang: "cpp", block: true)
})

Рэалізацыя метадаў шаблона вынесена ў файл tree.tpp, які падключаецца ў канцы tree.h: рэкурсіўная ўстаўка вузла, пошук, выдаленне вузла з апрацоўкай трох выпадкаў (адсутнасць левага паддрэва, адсутнасць правага паддрэва, наяўнасць абодвух паддрэў), абыходы дрэва для вываду, а таксама капіраванне і ачыстка паддрэў. Глабальнае дрэва #text("sku_tree_") і адлюстраванне дрэў па катэгорыях #text("category_trees_") утрымліваюцца ў класе InventoryManager і сінхронна перабудоўваюцца з кантэйнера #text("items_") метадам #text("rebuild_tree()") пасля кожнага змянення каталога (даданне, выдаленне, рэдагаванне, адмена і паўторнае выкананне дзеяння). Метады #text("has_article()"), #text("find_by_article_bst()"), #text("display_sku_tree()") і #text("display_category_tree()") працуюць праз гэтыя дрэвы, а модулі ConsoleUI.cpp і main.cpp звяртаюцца да іх апасродкавана праз InventoryManager.

Самі аб'екты каталога захоўваюцца ў кантэйнеры #text("items_") (псеўданім Items у файле Command.h), пабудаваным на аснове ўласнага шаблоннага дынамічнага масіва VectorContainer з укладзеным ітэратарам BasicIterator. Загалоўкавы файл кантэйнера і ітэратара VectorContainer.h прыведзены ніжэй:

#block(width: 100%, breakable: true, above: 6pt, below: 6pt, {
  set par(first-line-indent: 0pt, justify: false, leading: 0.35em)
  show raw: set text(font: ("Consolas", "DejaVu Sans Mono", "Liberation Mono"), size: 11pt)
  raw(compact-indent(read("src/VectorContainer.h")), lang: "cpp", block: true)
})

Для апрацоўкі паслядоўнасцей праз ітэратары распрацаваны ўласныя шаблонныя алгарытмы пошуку, падліку і сартавання ў загалоўкавым файле Algorithms.h:

#block(width: 100%, breakable: true, above: 6pt, below: 6pt, {
  set par(first-line-indent: 0pt, justify: false, leading: 0.35em)
  show raw: set text(font: ("Consolas", "DejaVu Sans Mono", "Liberation Mono"), size: 11pt)
  raw(compact-indent(read("src/Algorithms.h")), lang: "cpp", block: true)
})

Разам з уласнымі структурамі даных і алгарытмамі ў праграме выкарыстоўваюцца сродкі стандартнай бібліятэкі STL: кантэйнеры #text("std::vector") (для захоўвання выбарак тавараў, спіса пунктаў меню і назваў палёў), #text("std::map") (для табліцы загружаных катэгорый у InventoryManager), #text("std::stack") (для стэкаў #text("history_") і #text("redo_") сістэмы адмены і паўторнага выканання дзеянняў), #text("std::string") (для тэкставых палёў і радкоў файлаў), а таксама стандартныя алгарытмы #text("std::sort") (для стандартнага сартавання каталога ў #text("InventoryManager::sorted()")) і #text("std::transform") (для прывядзення радкоў да ніжняга рэгістра пры пошуку без уліку рэгістра).

== Распрацоўка дыяграмы класаў

Дыяграма класаў прыкладання прыведзена ў дадатку @app-class-diagram.

У аснове архітэктуры сістэмы ляжаць пяць узаемазвязаных груп тыпаў:
- іерархія камплектуючых: базавы абстрактны клас Component, прамежкавыя класы PeripheralDevice і InternalHardware і пяць канкрэтных класаў (Mouse, Keyboard, Monitor, Processor, _RAM_), якія ўтвараюць тры ўзроўні наследавання
- уласныя структуры даных і алгарытмы: шаблонны кантэйнер VectorContainer з ітэратарам BasicIterator, бінарнае дрэва пошуку BinaryTree з вузлом Node і шаблонныя алгарытмы модуля Algorithms.h
- іерархія каманд (шаблон «Каманда»): абстрактны клас Command і яго рэалізацыі AddCommand, EditCommand, RemoveCommand для адмены і паўторнага выканання аперацый
- іерархія выключэнняў: базавы клас InventoryException (ад #text("std::runtime_error")) і спадчыннікі FileException, ValidationException, NotFoundException
- кіруючыя і дапаможныя класы: InventoryManager (кіраванне каталогам, пошук, фільтрацыя, сартаванне, гісторыя змен і справаздачнасць), ComponentFactory (стварэнне аб'ектаў па катэгорыі), Logger (журналіраванне) і шаблонны клас Menu (кансольнае меню)

== Апісанне класаў

Ніжэй прыведзена апісанне класаў праграмы: для кожнага класа вызначаны прызначэнне, даныя (тып і імя поля) і метады. Назвы палёў і метадаў прыведзены так, як яны запісаны ў праграмным кодзе; параметры метадаў апушчаны. Поўны лістынг праграмы прадстаўлены ў дадатку @app-listing.

Клас Component -- абстрактны базавы клас таварнай пазіцыі, які вызначае агульныя ўласцівасці ўсіх камплектуючых і паліморфны інтэрфейс працы з імі.

Даныя класа:
- #text("int id_") -- нумар запісу ў межах катэгорыі
- #text("std::string article_") -- унікальны складскі артыкул
- #text("std::string name_") -- найменне і мадэль вырабу
- #text("std::string manufacturer_") -- вытворца
- #text("double price_") -- кошт адзінкі тавару
- #text("int quantity_") -- колькасць на складзе

Метады класа:
- #text("id()"), #text("article()"), #text("name()"), #text("manufacturer()"), #text("price()"), #text("quantity()") -- вяртаюць значэнні палёў
- #text("total()") -- вылічвае агульны кошт рэшткаў пазіцыі
- #text("set_id()"), #text("set_article()"), #text("set_name()"), #text("set_manufacturer()"), #text("set_price()"), #text("set_quantity()") -- правяраюць і ўстанаўліваюць новыя значэнні палёў
- #text("category_id()"), #text("category_name()"), #text("department()") -- чыста віртуальныя метады, якія вызначаюць катэгорыю і аддзел тавару
- #text("clone()") -- чыста віртуальны метад паліморфнага кланіравання, выкарыстоўваецца камандай рэдагавання
- #text("field_names()"), #text("set_field()") -- вяртаюць назвы рэдагуемых палёў і змяняюць поле па яго нумары
- #text("serialize()"), #text("deserialize()") -- запісваюць аб'ект у тэкставы радок і чытаюць яго з радка
- #text("print_header()"), #text("print_row()") -- выводзяць загаловак і радок табліцы каталога

Клас PeripheralDevice -- прамежкавы клас перыферыйных прылад, які расшырае Component інтэрфейсам падключэння.

Даныя класа:
- #text("std::string connection_") -- тып інтэрфейсу падключэння

Метады класа:
- #text("connection()"), #text("set_connection()") -- чытанне і праверка значэння поля
- #text("department()") -- вяртае аддзел Peripheral
- #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- дапаўняюць базавую рэалізацыю полем падключэння

Клас InternalHardware -- прамежкавы клас унутраных камплектуючых, які расшырае Component параметрам энергаспажывання.

Даныя класа:
- #text("int tdp_") -- энергаспажыванне ў ватах

Метады класа:
- #text("tdp()"), #text("set_tdp()") -- чытанне і праверка значэння поля
- #text("department()") -- вяртае аддзел Internal
- #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- дапаўняюць базавую рэалізацыю полем TDP

Клас Mouse наследуе PeripheralDevice і апісвае камп'ютарную мыш.

Даныя класа:
- #text("int dpi_") -- адчувальнасць сэнсара ў DPI

Метады класа:
- #text("dpi()"), #text("set_dpi()") -- чытанне і ўстаноўка адчувальнасці сэнсара
- #text("category_id()"), #text("category_name()"), #text("clone()"), #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- рэалізацыя віртуальных метадаў з улікам поля #text("dpi_")

Клас Keyboard наследуе PeripheralDevice і апісвае клавіятуру.

Даныя класа:
- #text("std::string switch_type_") -- тып пераключальнікаў

Метады класа:
- #text("switch_type()"), #text("set_switch_type()") -- чытанне і ўстаноўка тыпу пераключальнікаў
- #text("category_id()"), #text("category_name()"), #text("clone()"), #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- рэалізацыя віртуальных метадаў з улікам поля #text("switch_type_")

Клас Monitor наследуе PeripheralDevice і апісвае манітор.

Даныя класа:
- #text("int refresh_rate_") -- частата абнаўлення ў герцах

Метады класа:
- #text("refresh_rate()"), #text("set_refresh_rate()") -- чытанне і ўстаноўка частаты абнаўлення
- #text("category_id()"), #text("category_name()"), #text("clone()"), #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- рэалізацыя віртуальных метадаў з улікам поля #text("refresh_rate_")

Клас Processor наследуе InternalHardware і апісвае працэсар.

Даныя класа:
- #text("int clock_mhz_") -- тактавая частата ў мегагерцах

Метады класа:
- #text("clock_mhz()"), #text("set_clock_mhz()") -- чытанне і ўстаноўка тактавай частаты
- #text("category_id()"), #text("category_name()"), #text("clone()"), #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- рэалізацыя віртуальных метадаў з улікам поля #text("clock_mhz_")

Клас _RAM_ наследуе InternalHardware і апісвае модуль аператыўнай памяці.

Даныя класа:
- #text("int capacity_gb_") -- аб'ём модуля ў гігабайтах

Метады класа:
- #text("capacity_gb()"), #text("set_capacity_gb()") -- чытанне і ўстаноўка аб'ёму модуля
- #text("category_id()"), #text("category_name()"), #text("clone()"), #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- рэалізацыя віртуальных метадаў з улікам поля #text("capacity_gb_")

Клас VectorContainer -- шаблонны дынамічны масіў з падтрымкай семантыкі перамяшчэння і забаронай капіравання, неабходны для захоўвання #text("std::unique_ptr<Component>").

Даныя класа:
- #text("T* data_") -- указальнік на дынамічны буфер
- #text("size_t size_") -- колькасць элементаў
- #text("size_t cap_") -- ёмістасць буфера

Метады класа:
- #text("reserve()") -- перавылучае буфер пры яго запаўненні
- #text("push_back()"), #text("insert()"), #text("erase()") -- даюць магчымасць дадаваць элемент у канец, устаўляць па індэксе і выдаляць з вяртаннем элемента
- #text("operator[]()") -- доступ да элемента з кантролем межаў
- #text("size()"), #text("empty()"), #text("data()") -- вяртаюць памер, прыкмету пустаты і ўказальнік на буфер
- #text("begin()"), #text("end()") -- вяртаюць ітэратары абыходу

Укладзены клас BasicIterator -- шаблонны паслядоўны ітэратар кантэйнера VectorContainer.

Даныя класа:
- #text("U* p_") -- указальнік на бягучы элемент

Метады класа:
- #text("operator*()"), #text("operator->()") -- доступ да элемента
- #text("operator++()") -- перасоўванне на наступны элемент
- #text("operator==()"), #text("operator!=()") -- параўнанне ітэратараў

Клас BinaryTree -- шаблоннае бінарнае дрэва пошуку.

Даныя класа:
- #text("Node* root") -- корань дрэва (укладзеная структура Node з палямі #text("T data"), #text("Node* left"), #text("Node* right"))
- #text("int count") -- колькасць вузлоў

Метады класа:
- #text("add()"), #text("remove()") -- даданне і выдаленне значэння (рэкурсіўныя #text("insertNode()"), #text("removeNode()"), #text("findMin()"))
- #text("find()") -- пошук значэння па ключы (рэкурсіўны #text("findNode()"))
- #text("print()"), #text("printList()") -- вывад дрэва і адсартаванага спіса (#text("printSideways()"), #text("printInOrder()"))
- #text("clear()") -- ачыстка дрэва (#text("clearNode()"))
- #text("size()"), #text("isEmpty()") -- колькасць вузлоў і прыкмета пустаты
- канструктар капіравання, аператар прысвойвання і дэструктар -- глыбокае капіраванне і вызваленне памяці (#text("copyNode()"))

Структура SkuRecord -- запіс індэкса бінарнага дрэва.

Даныя структуры:
- #text("std::string article") -- артыкул (ключ параўнання)
- #text("const Component* component") -- невалодаючы ўказальнік на тавар

Метады структуры:
- #text("operator<()"), #text("operator==()") -- параўнанне запісаў па артыкуле

Структура MetricRecord -- запіс індэкса бінарнага дрэва катэгорыі па ключавой лікавай характарыстыцы.

Даныя структуры:
- #text("double metric") -- лікавае значэнне ключавой характарыстыкі катэгорыі
- #text("std::string label") -- адфарматаваны подпіс значэння з адзінкай вымярэння
- #text("std::string article") -- артыкул для развязвання роўных значэнняў
- #text("const Component* component") -- невалодаючы ўказальнік на тавар

Метады структуры:
- #text("operator<()"), #text("operator==()") -- параўнанне па #text("metric") з развязваннем супадзенняў па артыкуле

Структура FilterCriteria захоўвае набор выбраных карыстальнікам параметраў камбінаванай фільтрацыі (спіс катэгорый, ідэнтыфікатар, артыкул, найменне, вытворца, дыяпазоны кошту, рэшты, DPI, частаты абнаўлення, TDP, тактавай частаты, аб'ёму АЗП, інтэрфейс падключэння і тып пераключальнікаў).

Клас Command -- абстрактны інтэрфейс каманды, якая можа быць выканана і адменена.

Метады класа:
- #text("execute()") -- выкананне каманды
- #text("undo()") -- адмена каманды
- #text("description()") -- тэкставае апісанне для часопіса

Клас AddCommand дадае тавар у канец каталога.

Даныя класа:
- #text("Items& items_") -- спасылка на кантэйнер тавараў
- #text("std::unique_ptr<Component> item_") -- уладальны ўказальнік на новы тавар
- #text("std::string article_") -- артыкул для часопіса

Метады класа:
- #text("execute()") -- перадае тавар у кантэйнер
- #text("undo()") -- вяртае апошні тавар з кантэйнера ў поле #text("item_")
- #text("description()") -- апісанне аперацыі

Клас RemoveCommand выдаляе тавар з захаваннем яго пазіцыі.

Даныя класа:
- #text("Items& items_") -- спасылка на кантэйнер тавараў
- #text("size_t index_") -- пазіцыя тавару
- #text("std::string article_") -- артыкул для часопіса
- #text("std::unique_ptr<Component> removed_") -- выдалены тавар

Метады класа:
- #text("execute()") -- выдаляе тавар і захоўвае яго ў #text("removed_")
- #text("undo()") -- устаўляе тавар назад па індэксе #text("index_")
- #text("description()") -- апісанне аперацыі

Клас EditCommand змяняе поле тавару.

Даныя класа:
- #text("Items& items_") -- спасылка на кантэйнер тавараў
- #text("size_t index_") -- пазіцыя тавару
- #text("int field_") -- нумар поля
- #text("std::string value_") -- новае значэнне
- #text("std::string article_") -- артыкул для часопіса
- #text("std::unique_ptr<Component> old_") -- рэзервовая копія тавару да змянення

#block(sticky: true, above: 0pt, below: 4pt)[Метады класа:]
- #text("execute()") -- кланіруе тавар у #text("old_") і змяняе поле
- #text("undo()") -- аднаўляе тавар з #text("old_")
- #text("description()") -- апісанне аперацыі

Паўторнае выкананне каманды выклікам #text("execute()") пасля яе адмены вяртае каталог у стан пасля дзеяння, таму асобныя метады для паўтору ў класах каманд не патрэбны.

Клас InventoryManager -- цэнтральны клас кіравання каталогам, пошукам, справаздачамі і гісторыяй змен.

Даныя класа:
- #text("std::string dir_") -- каталог файлаў даных
- #text("Items items_") -- кантэйнер тавараў
- #text("std::map<int, CategoryInfo> categories_") -- табліца загружаных катэгорый
- #text("std::stack<std::unique_ptr<Command>> history_") -- стэк выкананых каманд для адмены
- #text("std::stack<std::unique_ptr<Command>> redo_") -- стэк адмененых каманд для паўторнага выканання
- #text("bool modified_") -- прыкмета незахаваных змен
- #text("BinaryTree<SkuRecord> sku_tree_") -- глабальнае бінарнае дрэва артыкулаў
- #text("std::map<int, BinaryTree<MetricRecord>> category_trees_") -- бінарныя дрэвы па катэгорыях па ключавой характарыстыцы

Метады класа:
- #text("load_all()"), #text("save_all()") -- загрузка каталога з файлаў і яго захаванне
- #text("add()"), #text("remove()"), #text("edit()") -- змяненне каталога праз створаную каманду
- #text("undo()") -- здымае каманду з #text("history_"), адмяняе яе і пераносіць у #text("redo_")
- #text("redo()") -- здымае каманду з #text("redo_"), выконвае яе паўторна і вяртае ў #text("history_")
- #text("can_undo()"), #text("can_redo()") -- паказваюць, ці ёсць каманды для адмены і паўтору
- #text("push_done()") -- запісвае выкананую каманду ў часопіс і #text("history_"), ачышчае #text("redo_")
- #text("find_by_article()"), #text("find_by_article_bst()"), #text("has_article()"), #text("display_sku_tree()"), #text("display_category_tree()"), #text("category_tree_metric_name()") -- пошук і праверка праз дрэва #text("sku_tree_"), а таксама вывад глабальнага дрэва і дрэў па катэгорыях
- #text("rebuild_tree()") -- сінхронная перабудова #text("sku_tree_") і #text("category_trees_") з кантэйнера
- #text("all()"), #text("filter_by_category()"), #text("filter_by_department()"), #text("filter_low_stock()"), #text("filter_by_attributes()") -- выбаркі і камбінаваная фільтрацыя тавараў па любых выбраных атрыбутах праз FilterCriteria
- #text("search_by_name()"), #text("search_by_manufacturer()"), #text("search_by_price()") -- пошук па прыкметах
- #text("sorted()") -- сартаванне ўласным або стандартным алгарытмам
- #text("write_report()") -- фарміраванне справаздачы па рэштках
- #text("next_id()"), #text("index_of()"), #text("path()"), #text("size()"), #text("modified()") -- дапаможныя метады

Структура CategoryInfo захоўвае апісанне адной катэгорыі тавараў.

Даныя структуры:
- #text("int id") -- ідэнтыфікатар катэгорыі
- #text("std::string name") -- назва катэгорыі
- #text("std::string file") -- імя файла катэгорыі

Клас ComponentFactory -- фабрычны клас для стварэння аб'ектаў тавараў па ідэнтыфікатары катэгорыі.

Метады класа:
- #text("create()") -- статычны метад, які па ідэнтыфікатары катэгорыі стварае адпаведны аб'ект тавару

Шаблонны клас #text("Menu<Context>") (файл Menu.h) -- кансольнае меню, у якім кожны пункт звязвае тэкставы надпіс з дзеяннем над аб'ектам тыпу Context (у праграме -- InventoryManager).

Даныя класа:
- #text("std::string title_") -- загаловак меню
- #text("std::vector<Item> items_") -- вектар пунктаў (укладзеная структура Item з палямі #text("std::string title"), #text("Action action"), #text("bool admin_only"))

Метады класа:
- #text("add()") -- дадае пункт у меню
- #text("count()") -- вяртае колькасць пунктаў, даступных для ролі
- #text("print()") -- выводзіць даступныя пункты з нумарацыяй і пункт выхаду
- #text("run()") -- выконвае дзеянне абранага пункта над кантэкстам

Меню #text("Menu<InventoryManager>") збіраецца ў функцыі #text("build_menu()") файла main.cpp; агульныя пункты ідуць першымі, адміністрацыйныя -- пасля іх.

Клас Logger -- статычны клас журналіравання.

Метады класа:
- #text("set_file()") -- задае шлях да файла часопіса
- #text("set_role()") -- задае ролю бягучага карыстальніка
- #text("log()") -- запісвае падзею з адзнакай часу

Класы выключэнняў: InventoryException (база, наследуе #text("std::runtime_error")) і яго нашчадкі ValidationException (памылкі даных), FileException (памылкі файлаў) і NotFoundException (адсутнасць тавару або катэгорыі). Уласных палёў і метадаў яны не маюць.

Функцыі прасторы імёнаў cli у файле ConsoleUI.cpp рэалізуюць кансольны інтэрфейс: #text("read_line()"), #text("read_int()"), #text("read_double()") -- бяспечны ўвод; #text("print_banner()") -- вывад загалоўка; #text("show_filter_menu()"), #text("search()"), #text("sort_menu()") -- прагляд і пошук; #text("add_item()"), #text("edit_item()") -- дыялогі змянення каталога.
