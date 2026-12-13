== Апісанне класаў

Ніжэй прыведзена апісанне класаў праграмы: для кожнага класа вызначаны прызначэнне, палі і метады. Назвы палёў і метадаў прыведзены так, як яны запісаны ў праграмным кодзе; параметры метадаў апушчаны. Поўны лістынг праграмы прадстаўлены ў дадатку @app-listing.

=== Іерархія тавараў

Клас Component -- абстрактны базавы клас таварнай пазіцыі, які вызначае агульныя ўласцівасці ўсіх камплектуючых і паліморфны інтэрфейс працы з імі.

Палі класа:
- #text("id_") -- нумар запісу ў межах катэгорыі
- #text("article_") -- унікальны складскі артыкул
- #text("name_") -- найменне і мадэль вырабу
- #text("manufacturer_") -- вытворца
- #text("price_") -- кошт адзінкі тавару
- #text("quantity_") -- колькасць на складзе

Метады класа:
- #text("id()"), #text("article()"), #text("name()"), #text("manufacturer()"), #text("price()"), #text("quantity()") -- вяртаюць значэнні палёў
- #text("total()") -- вылічвае агульны кошт рэшткаў пазіцыі
- #text("set_id()"), #text("set_article()"), #text("set_name()"), #text("set_manufacturer()"), #text("set_price()"), #text("set_quantity()") -- правяраюць і ўстанаўліваюць новыя значэнні палёў
- #text("category_id()"), #text("category_name()"), #text("department()") -- чыста віртуальныя метады, якія вызначаюць катэгорыю і аддзел тавару
- #text("clone()") -- чыста віртуальны метад паліморфнага кланіравання, выкарыстоўваецца камандай рэдагавання
- #text("field_names()"), #text("set_field()") -- вяртаюць назвы рэдагуемых палёў і змяняюць поле па яго нумары
- #text("serialize()"), #text("deserialize()") -- запісваюць аб'ект у тэкставы радок і чытаюць яго з радка
- #text("print_header()"), #text("print_row()") -- выводзяць загаловак і радок табліцы каталога

Клас PeripheralDevice -- прамежкавы клас перыферыйных прылад, які расшырае Component інтэрфейсам падключэння. Поле: #text("connection_") -- тып падключэння. Метады: #text("connection()"), #text("set_connection()") -- чытанне і праверка значэння поля; #text("department()") -- вяртае аддзел Peripheral; #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()"), #text("print_row()") -- дапаўняюць базавую рэалізацыю полем падключэння.

Клас InternalHardware -- прамежкавы клас унутраных камплектуючых. Поле: #text("tdp_") -- энергаспажыванне ў ватах. Метады: #text("tdp()"), #text("set_tdp()") -- чытанне і праверка значэння поля; #text("department()") -- вяртае аддзел Internal; астатнія віртуальныя метады дапаўняюць базавую рэалізацыю полем TDP.

Канкрэтныя класы Mouse, Keyboard, Monitor, Processor і RAM рэалізуюць чыста віртуальныя метады базавага класа і захоўваюць уласныя характарыстыкі:
- Mouse (наследуе PeripheralDevice): поле #text("dpi_") -- адчувальнасць сэнсара; метады #text("dpi()"), #text("set_dpi()")
- Keyboard (наследуе PeripheralDevice): поле #text("switch_type_") -- тып пераключальнікаў; метады #text("switch_type()"), #text("set_switch_type()")
- Monitor (наследуе PeripheralDevice): поле #text("refresh_rate_") -- частата абнаўлення; метады #text("refresh_rate()"), #text("set_refresh_rate()")
- Processor (наследуе InternalHardware): поле #text("clock_mhz_") -- тактавая частата; метады #text("clock_mhz()"), #text("set_clock_mhz()")
- RAM (наследуе InternalHardware): поле #text("capacity_gb_") -- аб'ём модуля; метады #text("capacity_gb()"), #text("set_capacity_gb()")

Кожны з гэтых класаў таксама перавызначае метады #text("category_id()"), #text("category_name()"), #text("clone()"), #text("field_names()"), #text("set_field()"), #text("serialize()"), #text("deserialize()"), #text("print_header()") і #text("print_row()") для ўліку ўласнага поля.

=== Кантэйнер і бінарнае дрэва

Клас VectorContainer -- шаблонны дынамічны масіў з падтрымкай семантыкі перамяшчэння і забаронай капіравання, неабходны для захоўвання #text("std::unique_ptr<Component>").

Палі класа:
- #text("data_") -- указальнік на дынамічны буфер
- #text("size_") -- колькасць элементаў
- #text("cap_") -- ёмістасць буфера

Метады класа:
- #text("reserve()") -- перавылучае буфер пры яго запаўненні
- #text("push_back()"), #text("insert()"), #text("erase()") -- даюць магчымасць дадаваць элемент у канец, устаўляць па індэксе і выдаляць з вяртаннем элемента
- #text("operator[]()") -- доступ да элемента з кантролем межаў
- #text("size()"), #text("empty()"), #text("data()") -- вяртаюць памер, прыкмету пустаты і ўказальнік на буфер
- #text("begin()"), #text("end()") -- вяртаюць ітэратары абыходу

Укладзены клас BasicIterator -- шаблонны паслядоўны ітэратар. Поле: #text("p_") -- указальнік на бягучы элемент. Метады: #text("operator*()"), #text("operator->()") -- доступ да элемента; #text("operator++()") -- перасоўванне на наступны элемент; #text("operator==()"), #text("operator!=()") -- параўнанне ітэратараў.

Клас BinaryTree -- шаблоннае бінарнае дрэва пошуку. Поля: #text("root") -- корань дрэва; #text("count") -- колькасць вузлоў. Укладзеная структура Node змяшчае #text("data") (значэнне) і ўказальнікі #text("left"), #text("right") на паддрэвы. Метады класа:
- #text("add()"), #text("remove()") -- даданне і выдаленне значэння (рэкурсіўныя #text("insertNode()"), #text("removeNode()"), #text("findMin()"))
- #text("find()") -- пошук значэння па ключы (рэкурсіўны #text("findNode()"))
- #text("print()"), #text("printList()") -- вывад дрэва і адсартаванага спіса (#text("printSideways()"), #text("printInOrder()"))
- #text("clear()") -- ачыстка дрэва (#text("clearNode()"))
- #text("size()"), #text("isEmpty()") -- колькасць вузлоў і прыкмета пустаты
- канструктар капіравання, аператар прысвойвання і дэструктар -- глыбокае капіраванне і вызваленне памяці (#text("copyNode()"))

Структура SkuRecord -- запіс індэкса дрэва. Палі: #text("article") -- артыкул (ключ параўнання); #text("component") -- невалодаючы ўказальнік на тавар. Метады: #text("operator<()"), #text("operator==()") -- параўнанне запісаў па артыкуле.

=== Шаблон «Каманда» і кіраванне каталогам

Клас Command -- абстрактны інтэрфейс каманды, якая можа быць выканана і адменена. Метады: #text("execute()") -- выкананне; #text("undo()") -- адмена; #text("description()") -- тэкставае апісанне для часопіса.

Клас AddCommand дадае тавар у канец каталога. Палі: #text("items_") -- спасылка на кантэйнер тавараў; #text("item_") -- уладальны указальнік на новы тавар; #text("article_") -- артыкул для часопіса. Метады: #text("execute()") -- перадае тавар у кантэйнер; #text("undo()") -- вяртае апошні тавар з кантэйнера ў поле #text("item_"); #text("description()").

Клас RemoveCommand выдаляе тавар з захаваннем яго пазіцыі. Палі: #text("items_"); #text("index_") -- пазіцыя тавару; #text("article_"); #text("removed_") -- выдалены тавар. Метады: #text("execute()") -- выдаляе тавар і захоўвае яго ў #text("removed_"); #text("undo()") -- устаўляе тавар назад па індэксе #text("index_"); #text("description()").

Клас EditCommand змяняе поле тавару. Палі: #text("items_"); #text("index_"); #text("field_") -- нумар поля; #text("value_") -- новае значэнне; #text("article_"); #text("old_") -- рэзервовая копія тавару да змянення. Метады: #text("execute()") -- кланіруе тавар у #text("old_") і змяняе поле; #text("undo()") -- аднаўляе тавар з #text("old_"); #text("description()").

Паўторнае выкананне каманды выклікам #text("execute()") пасля яе адмены вяртае каталог у стан пасля дзеяння, таму асобныя метады для паўтору ў класах каманд не патрэбны.

Клас InventoryManager -- цэнтральны клас кіравання каталогам, пошукам, справаздачамі і гісторыяй змен.

Палі класа:
- #text("dir_") -- каталог файлаў даных
- #text("items_") -- кантэйнер тавараў
- #text("categories_") -- табліца загружаных катэгорый
- #text("history_") -- стэк выкананых каманд для адмены
- #text("redo_") -- стэк адмененых каманд для паўторнага выканання
- #text("modified_") -- прыкмета незахаваных змен
- #text("sku_tree_") -- бінарнае дрэва артыкулаў

Метады класа:
- #text("load_all()"), #text("save_all()") -- загрузка каталога з файлаў і яго захаванне
- #text("add()"), #text("remove()"), #text("edit()") -- змяненне каталога праз створаную каманду
- #text("undo()") -- здымае каманду з #text("history_"), адмяняе яе і пераносіць у #text("redo_")
- #text("redo()") -- здымае каманду з #text("redo_"), выконвае яе паўторна і вяртае ў #text("history_")
- #text("can_undo()"), #text("can_redo()") -- паказваюць, ці ёсць каманды для адмены і паўтору
- #text("push_done()") -- запісвае выкананую каманду ў часопіс і #text("history_"), ачышчае #text("redo_")
- #text("find_by_article()"), #text("find_by_article_bst()"), #text("has_article()"), #text("display_sku_tree()") -- пошук і праверка праз дрэва #text("sku_tree_"), яго вывад
- #text("rebuild_tree()") -- перабудова дрэва з кантэйнера
- #text("all()"), #text("filter_by_category()"), #text("filter_by_department()"), #text("filter_low_stock()") -- выбаркі тавараў
- #text("search_by_name()"), #text("search_by_manufacturer()"), #text("search_by_price()") -- пошук па прыкметах
- #text("sorted()") -- сартаванне ўласным або стандартным алгарытмам
- #text("write_report()") -- фарміраванне справаздачы па рэштках
- #text("next_id()"), #text("index_of()"), #text("path()"), #text("size()"), #text("modified()") -- дапаможныя метады

Структура CategoryInfo захоўвае ідэнтыфікатар, назву і імя файла катэгорыі (палі #text("id"), #text("name"), #text("file")).

=== Дапаможныя класы і інтэрфейс

Клас ComponentFactory утрымлівае статычны метад #text("create()"), які па ідэнтыфікатары катэгорыі стварае адпаведны аб'ект тавару.

Клас Logger -- статычны клас журналіравання. Метады: #text("set_file()") -- шлях да файла часопіса; #text("set_role()") -- роля бягучага карыстальніка; #text("log()") -- запіс падзеі з адзнакай часу.

Класы выключэнняў: InventoryException (база, наследуе #text("std::runtime_error")) і яго нашчадкі ValidationException (памылкі даных), FileException (памылкі файлаў) і NotFoundException (адсутнасць тавару або катэгорыі). Уласных палёў і метадаў яны не маюць.

Функцыі прасторы імёнаў cli у файле ConsoleUI.cpp рэалізуюць кансольны інтэрфейс: #text("read_line()"), #text("read_int()"), #text("read_double()") -- бяспечны ўвод; #text("print_banner()"), #text("print_menu()") -- вывад загалоўка і меню; #text("show_filter_menu()"), #text("search()"), #text("sort_menu()") -- прагляд і пошук; #text("add_item()"), #text("edit_item()") -- дыялогі змянення каталога.
