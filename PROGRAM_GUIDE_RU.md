# Полное руководство по курсовой работе: теория + разбор программы

**Тема:** Информационная система по продаже компьютерных комплектующих (консольное приложение, C++17, CMake).
Документ объясняет **теорию**, **архитектуру**, **поток выполнения** и **весь код** из `src/` — файл за файлом, класс за классом, с указанием *где и зачем* используется каждый метод.

> Исходники: [src/](src/). Сборка: `cmake -S . -B build && cmake --build build`, запуск: `./build/shop data`.

---

## Оглавление

1. [Что делает программа](#1-что-делает-программа)
2. [Структура проекта и сборка](#2-структура-проекта-и-сборка)
3. [Теория C++, которая используется в проекте](#3-теория-c-которая-используется-в-проекте)
4. [Архитектура: слои и связи](#4-архитектура-слои-и-связи)
5. [Формат данных (файлы)](#5-формат-данных-файлы)
6. [Разбор кода по файлам](#6-разбор-кода-по-файлам)
7. [Сквозные сценарии (что вызывается при действии пользователя)](#7-сквозные-сценарии)
8. [Карта «где какой метод используется»](#8-карта-где-какой-метод-используется)
9. [Сложность алгоритмов и тонкие места](#9-сложность-алгоритмов-и-тонкие-места)
10. [Вопросы к защите и краткие ответы](#10-вопросы-к-защите)

---

## 1. Что делает программа

Складской каталог компьютерных комплектующих. Пять категорий товаров:

| ID | Категория | Класс | Спец. поле |
|----|-----------|-------|------------|
| 1 | Мыши | `Mouse` | `dpi_` |
| 2 | Клавиатуры | `Keyboard` | `switch_type_` |
| 3 | Мониторы | `Monitor` | `refresh_rate_` |
| 4 | Процессоры | `Processor` | `clock_mhz_` |
| 5 | Оперативная память | `RAM` | `capacity_gb_` |

Возможности:

- загрузка каталога из текстовых файлов с валидацией (битые строки пропускаются, считаются);
- две роли: **Администратор** (полный доступ) и **Пользователь** (только чтение);
- просмотр, фильтрация (по категории, отделу, остатку, многопараметрическая), поиск (SKU через BST, производитель, имя, цена);
- сортировка по 4 ключам своим алгоритмом (выбором) или `std::sort`;
- визуализация бинарных деревьев поиска (глобальное по SKU и по категориям);
- добавление / редактирование / удаление, **Undo/Redo** (паттерн «Команда»);
- сохранение на диск, отчёт `inventory_report.txt`, журнал `logs.txt`.

---

## 2. Структура проекта и сборка

```
CMakeLists.txt
src/
  main.cpp            — точка входа, меню, главный цикл, роли
  ConsoleUI.{h,cpp}   — ввод/вывод, диалоги (namespace cli)
  Menu.h              — шаблон Menu<Context>
  InventoryManager.{h,cpp} — ядро: хранилище, деревья, команды, поиск, отчёт
  Command.h           — Command, AddCommand, RemoveCommand, EditCommand
  Component.{h,cpp}   — абстрактный базовый класс товара
  Peripherals.{h,cpp} — PeripheralDevice, Mouse, Keyboard, Monitor
  Internals.{h,cpp}   — InternalHardware, Processor, RAM
  ComponentFactory.{h,cpp} — фабрика
  VectorContainer.{h,tpp}  — собственный динамический массив + итератор
  tree.{h,tpp}        — шаблон BinaryTree<T>
  Algorithms.h        — find_if_own, count_if_own, sort_own
  validation.h        — trim, parse_int/double, check_range, check_text
  exceptions.h        — иерархия исключений
  constants.h         — константы, цвета ANSI
  Logger.{h,cpp}      — журнал
data/ — categories.txt, mice.txt, keyboards.txt, ..., logs.txt
examples/algorithms.cpp — демо контейнера, алгоритмов, дерева
```

`CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.16)
project(ComponentShop CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
file(GLOB SRC src/*.cpp)          # собрать все .cpp из src
add_executable(shop ${SRC})       # исполняемый файл shop
```

- Стандарт C++17 нужен для: structured bindings (`for (const auto& [id, info] : ...)`), `inline constexpr`, `std::string_view`, `std::make_unique` (C++14).
- `.tpp`-файлы **не** компилируются отдельно: они подключаются из `.h` (`#include "tree.tpp"`) — это реализация шаблонов (шаблоны должны быть видны в месте инстанцирования).

---

## 3. Теория C++, которая используется в проекте

### 3.1. ООП: четыре принципа

| Принцип | Где в проекте |
|---------|---------------|
| **Инкапсуляция** | поля `protected`/`private` (`price_`, `items_`), доступ через геттеры/сеттеры; сеттеры валидируют (`set_price` → `check_range`) |
| **Наследование** | `Component → PeripheralDevice → Mouse`; `Component → InternalHardware → RAM`; `ValidationException → InventoryException → std::runtime_error` |
| **Полиморфизм** | `Items = VectorContainer<unique_ptr<Component>>`; вызов `item->print_row(os)` выбирает реализацию по реальному типу (виртуальные функции) |
| **Абстракция** | `Component` и `Command` — абстрактные классы с чисто виртуальными методами (`= 0`) |

### 3.2. Виртуальные функции и vtable

- `virtual` — вызов определяется **во время выполнения** по динамическому типу объекта (через таблицу виртуальных функций `vtable`, указатель `vptr` хранится в объекте).
- `= 0` — чисто виртуальная функция; класс становится абстрактным, создать объект нельзя.
- `override` — компилятор проверяет, что функция действительно переопределяет виртуальную.
- **Виртуальный деструктор** (`virtual ~Component() = default;`) обязателен: иначе `delete` через `Component*` / удаление `unique_ptr<Component>` вызвало бы только деструктор базового класса (UB).
- **Паттерн «вызов родителя + дополнение»**: `Mouse::serialize` вызывает `PeripheralDevice::serialize`, а тот — `Component::serialize`. Каждый уровень дописывает свои поля (цепочка вызовов вверх по иерархии).

### 3.3. Умные указатели и владение

- `std::unique_ptr<T>` — единоличное владение, копировать нельзя, можно **перемещать** (`std::move`). Освобождает память автоматически (RAII).
- Сырой указатель `const Component*` в `SkuRecord`/`MetricRecord` и в результатах поиска — **невладеющий** (наблюдатель). Владеет только `items_`.
- `std::make_unique<Mouse>(*this)` — копирующее создание (в `clone()`).

### 3.4. Семантика перемещения (move)

- `T&&` — rvalue-ссылка; `std::move(x)` приводит к rvalue, разрешая «украсть» ресурсы.
- В `VectorContainer`: move-конструктор и move-присваивание (`noexcept`), копирование запрещено `= delete` (иначе пришлось бы копировать `unique_ptr`, что невозможно).
- `std::exchange(o.data_, nullptr)` — «забрать значение и оставить nullptr в источнике» одной операцией.
- **Правило пяти**: если определяешь деструктор/копирование/перемещение — продумай все пять. В `VectorContainer` — деструктор + move ctor + move assign + удалённые copy ctor/assign. В `BinaryTree` — деструктор + copy ctor + copy assign (глубокое копирование).

### 3.5. Шаблоны (templates)

- **Шаблон класса**: `VectorContainer<T>`, `BinaryTree<T>`, `Menu<Context>`, вложенный `BasicIterator<U>`.
- **Шаблон функции**: `find_if_own`, `count_if_own`, `sort_own`, `check_range`.
- Требования к `T` (неявные «концепты»): для `BinaryTree<T>` нужны `operator<`, копирование и `operator<<`; для `VectorContainer<T>` — конструктор по умолчанию и move-присваивание.
- Реализация шаблонов — в заголовках (`.tpp`), т.к. компилятор должен видеть тело при инстанцировании.

### 3.6. Итераторы

`VectorContainer::BasicIterator<U>` — прямой итератор: `*`, `->`, `++` (префикс/постфикс), `==`, `!=`. Один шаблон порождает **два** итератора: `Iterator = BasicIterator<T>` и `ConstIterator = BasicIterator<const T>` (приём, избегающий дублирования кода). Благодаря `begin()/end()` работает range-based `for` и алгоритмы `find_if_own`.

### 3.7. Лямбда-выражения и `std::function`

- Лямбда: `[захват](параметры){тело}`. В проекте: компараторы сортировки (`[key](const Component* a, ...)`), лямбды-проверки, действия меню.
- `std::function<void(Context&)>` — универсальная обёртка вызываемого (хранит лямбду в `Menu::Item`).

### 3.8. Исключения

Иерархия:

```
std::runtime_error
 └─ InventoryException
     ├─ ValidationException   — неверный формат/диапазон
     ├─ FileException         — ошибки файлов/разбора записи
     └─ NotFoundException     — нет товара/категории
```

- `using std::runtime_error::runtime_error;` — **наследование конструкторов**.
- Ловим по ссылке: `catch (const InventoryException& e)` — предотвращает срезку (slicing), ловит всех потомков.
- Исключение-сигнал `EndOfInput` (пустая структура) — выход при закрытии `stdin` (Ctrl+D).
- **Гарантии безопасности исключений**: `EditCommand::execute` делает бэкап и применяет изменение; если `set_field` бросит — состояние объекта не изменено (строгая гарантия).

### 3.9. Паттерны проектирования

| Паттерн | Реализация |
|---------|-----------|
| **Command** (Команда) | `Command` + `AddCommand/RemoveCommand/EditCommand`; стеки `history_`/`redo_` в `InventoryManager` |
| **Factory** (Фабрика) | `ComponentFactory::create(category_id)` |
| **Prototype** (Прототип) | виртуальный `clone()` (копирование без знания конкретного типа) |
| **Template Method** (по духу) | цепочка `serialize`/`deserialize`/`print_*` в иерархии |
| **Singleton-подобный** (статический) | `Logger` со статическими методами и состоянием в анонимном namespace |
| **Iterator** | `VectorContainer::BasicIterator` |

### 3.10. Структуры данных

**Динамический массив (`VectorContainer`)**: буфер `data_`, `size_`, `cap_`. При переполнении ёмкость **удваивается** (начальная 8). Амортизированная вставка в конец — O(1); вставка/удаление в середине — O(n) (сдвиг).

**Бинарное дерево поиска (BST)**: для каждого узла: левое поддерево < узел < правое. Операции поиска/вставки/удаления — O(h), где h — высота; в среднем O(log n), в худшем (отсортированные данные) O(n) — дерево **не самобалансирующееся** (не AVL/красно-чёрное).

Удаление узла — три случая:
1. нет левого ребёнка → заменить правым;
2. нет правого → заменить левым;
3. два ребёнка → скопировать данные **in-order преемника** (минимум правого поддерева, `findMin`) в узел и удалить преемника из правого поддерева.

Обходы: симметричный (in-order: левое, корень, правое) даёт **отсортированный** порядок; «боковой» обход (right, node, left с отступом) рисует дерево повёрнутым на 90°.

**Стек** `std::stack`: LIFO — идеально для undo (последнее действие отменяется первым). Два стека: `history_` (выполненные), `redo_` (отменённые).

**`std::map<int, ...>`**: красно-чёрное дерево, ключи упорядочены, итерация по возрастанию ID (используется в `categories_` и `category_trees_`).

### 3.11. Сортировка выбором (selection sort)

На каждом шаге ищется минимум в неотсортированной части и ставится на текущую позицию. O(n²) сравнений, не более n−1 обменов, **неустойчивая**. `std::sort` — introsort, O(n log n). В меню есть выбор обоих алгоритмов — для демонстрации.

### 3.12. Работа со строками и UTF-8

`utf8_length` считает символы, пропуская байты-продолжения (`10xxxxxx`, т.е. `(c & 0xC0) == 0x80`). Нужна, чтобы лимит длины поля считался в **символах**, а не в байтах (кириллица — 2 байта).

### 3.13. Потоки ввода-вывода

- `std::getline(is, token, ';')` — чтение до разделителя `;` (формат записей).
- `std::istringstream` — разбор строки как потока (одна запись файла → `deserialize(ss)`).
- Манипуляторы: `std::setw`, `std::left/right`, `std::fixed`, `std::setprecision`, `std::put_time` — форматированный вывод таблиц.
- ANSI-коды `\033[...m` — цвета терминала (`UI::RED` и т.д.).

---

## 4. Архитектура: слои и связи

```mermaid
flowchart TD
    main["main.cpp<br/>Menu&lt;InventoryManager&gt; + роли + цикл"] --> cli["ConsoleUI (cli::*)<br/>диалоги, ввод"]
    main --> IM
    cli --> IM["InventoryManager<br/>ядро"]
    IM --> Items["Items = VectorContainer&lt;unique_ptr&lt;Component&gt;&gt;"]
    IM --> BT["BinaryTree&lt;SkuRecord&gt; / BinaryTree&lt;MetricRecord&gt;"]
    IM --> Cmd["Command: Add/Remove/Edit<br/>stack history_ / redo_"]
    IM --> Fac["ComponentFactory"]
    IM --> Log["Logger"]
    IM --> Alg["Algorithms.h: sort_own"]
    Items --> Comp["Component ← PeripheralDevice ← Mouse/Keyboard/Monitor<br/>Component ← InternalHardware ← Processor/RAM"]
    Comp --> Val["validation.h + exceptions.h + constants.h"]
```

**Ключевая идея:** `InventoryManager` — единственный владелец данных. UI не меняет данные напрямую — только через методы менеджера, что гарантирует журналирование, Undo и актуальность индексов (деревьев).

---

## 5. Формат данных (файлы)

`categories.txt` (разделитель `;`): `id;Название;файл;описание`. Менеджер читает только первые 3 поля.

```
1;Mice;mice.txt;Wired and wireless mice
```

Файлы товаров — по порядку полей сериализации:

| Категория | Формат записи |
|-----------|---------------|
| Мышь | `id;SKU;name;manufacturer;price;qty;connection;dpi` |
| Клавиатура | `id;SKU;name;manufacturer;price;qty;connection;switch_type` |
| Монитор | `id;SKU;name;manufacturer;price;qty;connection;refresh_rate` |
| Процессор | `id;SKU;name;manufacturer;price;qty;tdp;clock_mhz` |
| RAM | `id;SKU;name;manufacturer;price;qty;tdp;capacity_gb` |

Пример: `101;M-001;G Pro Wireless;Logitech;350.50;15;Wireless;25600`.

ID товара формируется как `category_id * 100 + n` (101, 102, ... для мышей; 201... для клавиатур) — см. `next_id`.

`logs.txt` — журнал: `ГГГГ-ММ-ДД чч:мм:сс | Роль | Действие`.

---

## 6. Разбор кода по файлам

Порядок — от фундамента к вершине.

### 6.1. `constants.h` — константы

```cpp
namespace UI {
    inline constexpr std::string_view RESET = "\033[0m";
    inline constexpr std::string_view RED   = "\033[31m"; ...
}
inline constexpr int MENU_EXIT = 0;
inline constexpr int MENU_MAX  = 11;
inline constexpr int ARTICLE_LEN = 16, NAME_LEN = 32;
inline constexpr double MIN_PRICE = 0.01, MAX_PRICE = 1'000'000.0;
inline constexpr int MIN_QUANTITY = 0, MAX_QUANTITY = 100'000;
// диапазоны DPI, REFRESH, TDP, CLOCK, CAPACITY
inline constexpr int CAT_MOUSE = 1 ... CAT_RAM = 5;
inline constexpr int LOW_STOCK_THRESHOLD = 5;
```

- `inline constexpr` (C++17) — константа времени компиляции, определённая в заголовке без нарушения ODR (одно определение на всю программу).
- `string_view` — лёгкая ссылка на строковый литерал без копирования.
- `1'000'000` — разделитель разрядов (C++14).
- **Где используется:** цвета — везде в выводе; `MIN_/MAX_*` — в сеттерах (`check_range`); `CAT_*` — `category_id()`, фабрика; `LOW_STOCK_THRESHOLD` — подсветка красным в `print_table`/`print_card` и фильтр «мало на складе»; `MENU_MAX`/`MENU_EXIT` — границы ввода меню в `main`.

### 6.2. `exceptions.h` — исключения

Четыре структуры (см. 3.8). Конструкторы наследуются через `using`. `struct` вместо `class` — чтобы наследование было публичным по умолчанию.

- **Где бросаются:** `ValidationException` — `validation.h`, сеттеры, `add`, `filter_by_attributes`, `search_by_price`; `FileException` — `read_token`, `load_all`, `save_all`, `write_report`; `NotFoundException` — `ComponentFactory::create`, `index_of`, `find_by_article`, `display_category_tree`.
- **Где ловятся:** `load_all` (по записи — продолжает работу), `cli::read_int/read_double/add_item` (повтор ввода), главный цикл `main` (сообщение «Operation Failed»), внешний `try` в `main` (критическая ошибка → код 1).

### 6.3. `validation.h` — проверка и разбор

| Функция | Что делает | Где вызывается |
|---------|-----------|----------------|
| `utf8_length(s)` | число символов UTF-8 | `check_text` |
| `trim(s)` | убрать пробелы/`\t\r\n` по краям | `split`, `read_token`, `parse_*`, `read_line`, `set_field` |
| `check_text(v, field, max)` | не пусто, длина ≤ max, нет `;` | `set_article/name/manufacturer`, `set_switch_type` |
| `parse_int(raw, field)` | `stoi` + проверка, что разобрана вся строка (`pos == size`) | десериализация, `set_field`, `cli::read_int` |
| `parse_double(raw, field)` | то же для `stod` | `set_price` через `set_field`, `read_double` |
| `check_range<T>(v, lo, hi, field)` | шаблон: `lo ≤ v ≤ hi`, иначе исключение с текстом | все сеттеры числовых полей, `read_int` |
| `format_double(v, prec)` | `fixed + setprecision` | сериализация цены, таблицы, отчёт |

Нюансы:
- `catch (...)` в `parse_int` ловит `std::invalid_argument`/`out_of_range` из `stoi` и преобразует в `ValidationException`.
- Проверка `pos != text.size()` отсекает `"12abc"` (иначе `stoi` вернул бы 12).
- Запрет `;` в тексте нужен, чтобы **не сломать формат файла** (`;` — разделитель).
- `check_range` — шаблон: работает и с `int`, и с `double`.

### 6.4. `Algorithms.h` — собственные алгоритмы

```cpp
template <typename It, typename Pred>
It find_if_own(It first, It last, Pred pred) {
    for (; first != last; ++first)
        if (pred(*first)) return first;
    return last;
}
```
Линейный поиск первого элемента, удовлетворяющего предикату. Возвращает итератор (`last` — «не найдено»).

```cpp
template <typename It, typename Pred>
size_t count_if_own(It first, It last, Pred pred);   // счётчик подходящих
```

```cpp
template <typename It, typename Less>
void sort_own(It first, It last, Less less) {
    for (It i = first; i != last; ++i) {
        It smallest = i;
        It j = i; ++j;
        for (; j != last; ++j)
            if (less(*j, *smallest)) smallest = j;
        if (smallest != i) std::swap(*i, *smallest);
    }
}
```
Сортировка выбором. Универсальна: работает с любыми прямыми итераторами (указатели, `std::vector::iterator`, `VectorContainer::Iterator`) и любым компаратором.

- **Где используется:** `sort_own` — в `InventoryManager::sorted` (пункт меню «Sort Catalog», вариант 1), на `std::vector<const Component*>`. `find_if_own`/`count_if_own` — демонстрация в `examples/algorithms.cpp` (требование курсовой: собственные шаблонные алгоритмы).

### 6.5. `VectorContainer.h/.tpp` — собственный контейнер

Поля: `T* data_`, `size_t size_`, `cap_`.

| Метод | Логика |
|-------|--------|
| `reserve(new_cap)` (private) | выделить `new T[new_cap]`, **переместить** старые элементы (`std::move`), `delete[]` старый буфер |
| `push_back(T value)` | если `size_==cap_` → `reserve(cap_==0 ? 8 : cap_*2)`; `data_[size_++] = std::move(value)` |
| `insert(index, value)` | проверка `index ≤ size_` (иначе `std::out_of_range`), при необходимости `reserve`, сдвиг вправо с конца, запись, `++size_` |
| `erase(index)` | проверка; `removed = std::move(data_[index])`; сдвиг влево; `data_[size_-1] = T()` (сбросить хвост); `--size_`; **возвращает** удалённое значение (нужно для Undo — `unique_ptr` нельзя потерять) |
| `operator[]` | с проверкой границ (const и неконстантная версии) |
| `size()`, `empty()`, `data()` | аксессоры; `data()` используется в `std::accumulate` отчёта |
| `begin()/end()` | итераторы (const и не-const перегрузки) |
| move ctor/assign | `std::exchange` — передача буфера; в assign сначала `delete[] data_`, защита от самоприсваивания `this != &o` |
| деструктор | `delete[] data_` |

**Где используется:** `Items = VectorContainer<unique_ptr<Component>>` — основное хранилище `items_` в `InventoryManager`; в `Command.h` (`items_.push_back/erase/insert/[]`); `load_all` (`items_ = Items()` — очистка move-присваиванием); `examples/algorithms.cpp` (`VectorContainer<int>`).

> Почему `erase` возвращает `T`, а не `void`: `RemoveCommand::undo` должна вернуть **тот же** объект назад на тот же индекс.

### 6.6. `tree.h/.tpp` — `BinaryTree<T>`

Вложенный `struct Node { T data; Node* left; Node* right; }`. Поля: `root`, `count`.

**Публичный интерфейс** (оболочки) и **приватные рекурсивные помощники**:

| Публичный | Приватный помощник | Идея |
|-----------|-------------------|------|
| `add(v)` | `insertNode(node, v, added)` | рекурсивный спуск; на `nullptr` создаёт узел; дубликат → `added=false`; возвращает корень поддерева (присвоение `node->left = ...` «подвешивает» результат) |
| `remove(v)` | `removeNode(node, v, removed)` | три случая удаления (см. 3.10); `findMin` для преемника |
| `find(v)` | `findNode` | бинарный поиск; публичный возвращает `const T*` или `nullptr` |
| `print(os)` | `printSideways(node, level, os)` | right → вывод с отступом `level*6` + `"--> "` → left (получается дерево лежа на боку) |
| `printList(os)` | `printInOrder` | левое–корень–правое → отсортированный список |
| `clear()` | `clearNode` | постордерное удаление (дети, затем узел) |
| copy ctor / `operator=` | `copyNode` | глубокое копирование (префиксный обход) |
| `size()`, `isEmpty()` | — | счётчик `count` ведётся в `add/remove` |

Сравнение элементов — только через `operator<` (равенство выводится: `!(a<b) && !(b<a)`), поэтому для `SkuRecord` и `MetricRecord` определён `operator<`.

**Где используется:** `InventoryManager::sku_tree_` (`BinaryTree<SkuRecord>`) и `category_trees_` (`map<int, BinaryTree<MetricRecord>>`). Операции: `add` (в `rebuild_tree`, `load_all`), `find` (`has_article`, `find_by_article_bst`), `clear` (`rebuild_tree`), `print/size/isEmpty` (отображение деревьев).

### 6.7. `Component.h/.cpp` — абстрактный базовый класс

```cpp
enum class Department { Peripheral, Internal };

class Component {
protected:
    int id_; std::string article_, name_, manufacturer_; double price_; int quantity_;
public:
    virtual ~Component() = default;
    // геттеры (inline), total() = price_ * quantity_
    // сеттеры с валидацией
    virtual int category_id() const = 0;
    virtual std::string category_name() const = 0;
    virtual Department department() const = 0;
    virtual std::vector<std::string> field_names() const;
    virtual void set_field(int field_no, const std::string& value);
    virtual void serialize(std::ostream&) const;
    virtual void deserialize(std::istream&);
    virtual void print_header(std::ostream&) const;
    virtual void print_row(std::ostream&) const;
    virtual std::unique_ptr<Component> clone() const = 0;
    bool operator==(const Component& other) const { return article_ == other.article_; }
};
std::string read_token(std::istream& is, const std::string& field);
```

**Сеттеры** (`Component.cpp`): `set_id` (1..1 000 000), `set_article` (`check_text`, ≤16), `set_name`/`set_manufacturer` (≤32), `set_price` (`MIN_PRICE..MAX_PRICE`), `set_quantity` (0..100 000). Единственная точка проверки данных — это обеспечивает инвариант класса при любом пути создания объекта (UI, файл, редактирование).

**`field_names()`** — список редактируемых полей для меню: `{"Price ($)", "Quantity", "Product Name", "Manufacturer"}`. Нумерация полей с 1 — совпадает с номерами `case` в `set_field`.

**`set_field(no, value)`** — switch: 1 цена (`parse_double`), 2 кол-во (`parse_int`), 3 имя (`trim`), 4 производитель, иначе `ValidationException("Invalid field index.")`. Потомки обрабатывают свои номера (5, 6) и остальное **делегируют родителю** (`else Component::set_field(...)`).

**`serialize(os)`**: `id;article;name;manufacturer;price(2 знака);quantity` — **без** завершающего `;` и перевода строки; потомок дописывает `;поле`.

**`deserialize(is)`**: цепочка `set_*(parse_*(read_token(...)))` — каждое поле одновременно читается и валидируется. `read_token` делает `getline(..., ';')`, при конце потока → `FileException("Missing record field: ...")`.

**`print_header/print_row`** — колонки фиксированной ширины (`setw`): ID 6, SKU 12, Name 30, Manufacturer 18, Price 10 (справа), Stock 7.

**Где используется `Component`:** везде как тип-интерфейс (`unique_ptr<Component>` в хранилище; `const Component*` в выборках).

### 6.8. `Peripherals.h/.cpp` — периферия

**`PeripheralDevice : Component`** (промежуточный, тоже абстрактный — `category_id`, `category_name`, `clone` не реализованы):
- поле `connection_` (по умолчанию `"USB"`);
- `department()` → `Department::Peripheral`;
- `set_connection` — допустимые значения `{"USB","Wireless","HDMI","DisplayPort"}` (`std::find` по `std::array`), иначе `ValidationException`;
- `field_names()` → базовые + `"Interface Connection"` (поле №5);
- `set_field`: `field_no == 5` → `set_connection(trim(value))`, иначе родитель;
- `serialize`: `Component::serialize` + `;connection_`;
- `deserialize`: `Component::deserialize` + `set_connection(read_token(...))`;
- `print_header/row`: родитель + колонка `Interface` (ширина 14).

**Конкретные классы** — все по одному шаблону (поле №6):

| Класс | Поле | Диапазон | Подпись поля | Вывод | `category_id` |
|-------|------|----------|--------------|-------|---------------|
| `Mouse` | `dpi_` (800) | 100..100000 | "Max DPI" | число | `CAT_MOUSE` |
| `Keyboard` | `switch_type_` ("Mechanical") | текст ≤32 | "Switch Mechanism" | строка | `CAT_KEYBOARD` |
| `Monitor` | `refresh_rate_` (60) | 30..1000 | "Refresh Rate (Hz)" | `"144Hz"` | `CAT_MONITOR` |

Каждый: `category_name()` (inline), `set_*`, `field_names()` (родитель + своё), `set_field` (`==6` своё иначе родитель), `serialize/deserialize` (родитель + своё), `print_*`, и **`clone()`** → `std::make_unique<Mouse>(*this)` (копирующий конструктор, сгенерированный компилятором).

### 6.9. `Internals.h/.cpp` — внутренние компоненты

Полная аналогия периферии.

- **`InternalHardware : Component`**: `tdp_` (65), `department()` → `Internal`, `set_tdp` (1..1000), поле №5 «Power TDP (Watts)», вывод колонки `TDP (W)` (`"65W"`).
- **`Processor`**: `clock_mhz_` (500..8000), поле №6 "Clock Speed (MHz)", вывод `"3700 MHz"`.
- **`RAM`**: `capacity_gb_` (1..1024), поле №6 "Capacity (GB)", вывод `"16 GB"`.

Важное следствие иерархии: у `Processor`/`RAM` поле №5 — это TDP, у периферии №5 — интерфейс. Одинаковые номера, но разный смысл — так получается из-за полиморфного `set_field`, поэтому UI не должен знать семантику номеров, а лишь берёт `field_names()` и передаёт индекс.

### 6.10. `ComponentFactory.h/.cpp` — фабрика

```cpp
std::unique_ptr<Component> ComponentFactory::create(int category_id) {
    switch (category_id) {
    case CAT_MOUSE:     return std::make_unique<Mouse>();
    ... 
    default: throw NotFoundException("Unknown product category ID: " + ...);
    }
}
```
Статический метод. Возвращает базовый указатель на конкретный объект (полиморфное создание).

**Где используется:**
- `InventoryManager::load_all` — (1) при чтении `categories.txt` как проверка, что ID категории известен: `ComponentFactory::create(info.id);`; (2) для каждой записи файла — создать пустой объект нужного типа и вызвать `deserialize`;
- `cli::add_item` — создать новый товар выбранной категории.

Добавление новой категории = новый класс + `case` в фабрике + константа `CAT_*` (принцип открытости/закрытости: остальной код не меняется).

### 6.11. `Command.h` — паттерн «Команда»

```cpp
using Items = VectorContainer<std::unique_ptr<Component>>;

class Command { virtual ~Command()=default; virtual void execute()=0; virtual void undo()=0; virtual std::string description() const=0; };
```

| Команда | Состояние | `execute()` | `undo()` |
|---------|-----------|-------------|----------|
| `AddCommand` | ссылка на `items_`, `item_`, `article_` | `push_back(move(item_))` (объект переходит в хранилище) | `item_ = erase(size-1)` (забирает обратно последний) |
| `RemoveCommand` | `index_`, `removed_` | `removed_ = erase(index_)` | `insert(index_, move(removed_))` — **на то же место** |
| `EditCommand` | `index_`, `field_`, `value_`, `old_` | `backup = clone()`; `set_field(...)`; **затем** `old_ = move(backup)` | `items_[index_] = move(old_)` (подмена старым клоном) |

Нюансы:
- `article_` кэшируется в конструкторе: после `move(item_)` указатель пуст, а `description()` должна работать.
- `redo` = повторный `execute()`: для `AddCommand` объект снова перемещается из `item_` в хранилище (после `undo` он туда вернулся), для `RemoveCommand` — снова `erase(index_)`; для `EditCommand` — снова бэкап и применение.
- Команды хранят **ссылку** `Items&` — они не должны жить дольше менеджера (в программе это так).

### 6.12. `Menu.h` — шаблонное меню

```cpp
template <typename Context> class Menu {
    using Action = std::function<void(Context&)>;
    struct Item { std::string title; Action action; bool admin_only; };
    ...
    void add(title, action, admin_only=false);
    size_t count(bool admin) const;
    void print(bool admin, std::ostream& os=std::cout) const;
    void run(int choice, bool admin, Context& ctx) const;
};
```

- `visible(item, admin)` = `admin || !item.admin_only` — обычному пользователю админские пункты скрыты.
- `print` нумерует **только видимые** пункты подряд (1..N), админские — жёлтым; последним выводится `0. Exit System`.
- `run(choice, ...)` проходит по пунктам, считает видимые и вызывает действие того, чей порядковый номер равен `choice`. Так нумерация для разных ролей согласована и между `print`, и между `run`.
- Контекст — `InventoryManager`; шаблон позволяет переиспользовать меню с любым типом контекста.
- Порядок добавления важен: общие пункты (5) идут **до** админских (6) — тогда у админа нумерация 1..11, у пользователя 1..5.

### 6.13. `Logger.h/.cpp` — журнал

Статический класс; состояние (`g_path`, `g_role`) — в анонимном namespace `.cpp` (внутреннее связывание, не видно снаружи).

- `set_file(path)`, `set_role(role)`;
- `log(action)` — открывает файл в режиме `std::ios::app` (дозапись), берёт `time(nullptr)`, переводит в локальное время (`localtime_s` на Windows через `#ifdef _WIN32`, иначе потокобезопасный `localtime_r`), пишет `put_time(...) | роль (setw 14) | действие`. Если файл не открылся — молча возвращается (логирование не должно ронять программу).
- **Где вызывается:** `main` (`set_file`, `set_role`); `InventoryManager` (`push_done`, `load_all`, `save_all`, `undo`, `redo`, `write_report`).

### 6.14. `InventoryManager.h/.cpp` — ядро

#### Вспомогательные типы (`.h`)

- `SortKey { Price=1, Name=2, Quantity=3, TotalValue=4 }` — приводится из `int` меню (`static_cast<SortKey>(key)`).
- `SkuRecord { string article; const Component* component; operator<, operator== }` — запись индекса по SKU. Ключ сравнения — артикул; `component` — невладеющий указатель.
- `MetricRecord { double metric; string label; string article; const Component* component; }` — запись дерева категории. Сравнение: по `metric`, при равенстве — по `article` (чтобы товары с одинаковым DPI не считались дубликатами и не отбрасывались деревом).
- `operator<<` для обеих — формат вывода узла: `[M-001]` и `[25600 DPI | M-001]`.
- `CategoryInfo { id, name, file }`.
- `FilterCriteria` — набор критериев; значение `-1` (или пустая строка / пустой вектор) означает «не фильтровать по этому полю».

#### Поля

```cpp
std::string dir_;                           // каталог данных
Items items_;                               // ВСЕ товары (владение)
std::map<int, CategoryInfo> categories_;    // загруженные категории
std::stack<std::unique_ptr<Command>> history_, redo_;
bool modified_;                             // есть несохранённые изменения
BinaryTree<SkuRecord> sku_tree_;            // индекс по SKU
std::map<int, BinaryTree<MetricRecord>> category_trees_;
```

#### Приватные методы

- **`path(file)`** — склейка `dir_ + "/" + file`.
- **`rebuild_tree()`** — очищает оба вида деревьев и заново проходит по `items_`: `sku_tree_.add(SkuRecord{...})`, `category_trees_[category_id].add(make_metric_record(*ptr))`. Вызывается после **любого** изменения (add/remove/edit/undo/redo/load), поэтому индекс всегда согласован с данными. Стоимость O(n log n) за операцию — приемлемо для учебного масштаба.
- **`has_article(article)`** — `sku_tree_.find(...) != nullptr` — O(log n) проверка уникальности SKU.
- **`index_of(article)`** — линейный поиск индекса в `items_` (нужен командам Remove/Edit, которым нужна позиция). Нет → `NotFoundException`.
- **`push_done(cmd)`** — журналирует, кладёт в `history_`, **очищает `redo_`** (`redo_ = std::stack<...>()`; новое действие делает отменённые недействительными), `modified_ = true`, `rebuild_tree()`.
- **`make_metric_record(item)`** (анонимный namespace в `.cpp`) — через `dynamic_cast` определяет реальный тип: Mouse → dpi, Monitor → refresh_rate, Processor → clock, RAM → capacity, иначе (клавиатура) → цена. Это ключ, по которому строится дерево категории. `dynamic_cast` — безопасное приведение вниз по иерархии (вернёт `nullptr`, если тип не тот; требует виртуальных функций → RTTI).
- **`split(line, sep)`** — `getline` по разделителю, каждая часть `trim`.
- **`lower(s)`** — `std::transform` + `tolower` для регистронезависимого поиска. Приведение к `unsigned char` — защита от UB для отрицательных `char`.

#### `load_all()` — загрузка (схема ПД2/ПД3 приложения)

1. Открыть `categories.txt`; нет файла → `FileException`.
2. Сбросить состояние: `items_ = Items()`, `categories_.clear()`, деревья, оба стека. `bad = 0`.
3. По строкам манифеста: пустые пропустить; `split(line, ';')`; если `< 3` частей → `FileException`; создать `CategoryInfo`, проверить ID пробным `ComponentFactory::create`; занести в `categories_`. Ошибка (`InventoryException`) → `++bad`, сообщение в `cerr`, **продолжить** со следующей строкой.
4. Для каждой категории открыть её файл (нет файла → в лог и `continue`). Для каждой непустой строки: создать пустой объект, `istringstream ss(line)`, `item->deserialize(ss)`; проверить, что в потоке не осталось лишнего (`ss.peek() != eof` → «Extraneous tokens»); проверить дубликат SKU (`has_article`); добавить в `sku_tree_` и `items_`. Любая ошибка → `++bad`, номер строки в `cerr`.
5. `rebuild_tree()` (строит и деревья категорий), `modified_ = false`, лог, `return bad`.

`main` выводит предупреждение, если `bad > 0`. Так программа **устойчива к повреждённым данным**: одна плохая строка не блокирует запуск.

#### `save_all()`
Для каждой категории открывает её файл с `std::ios::trunc` (перезапись), проходит по всем `items_`, записывает те, у которых `category_id()` совпадает, `serialize(out); out << '\n'`. Не удалось открыть → `FileException`. Затем `modified_ = false`.

#### `next_id(category_id)`
Стартовое значение `category_id*100`; берёт максимум среди товаров категории; возвращает `max+1`. Используется `cli::add_item`.

#### `add / remove / edit`
Общий шаблон: создать команду → `execute()` → `push_done(cmd)`.
- `add`: проверки (не `nullptr`; категория загружена; SKU уникален), `make_unique<AddCommand>`.
- `remove`: `RemoveCommand(items_, index_of(article))`.
- `edit`: `EditCommand(items_, index_of(article), field_no, value)`. Если `execute()` бросит исключение (неверное значение) — до `push_done` дело не дойдёт: ни в истории, ни в логе, ни `modified_` ничего не изменится.

#### `undo()` / `redo()`
- `undo`: пустой стек → `InventoryException`; взять вершину (`move`, `pop`), `cmd->undo()`, `rebuild_tree()`, `modified_ = true`, лог, `redo_.push(move(cmd))`.
- `redo`: симметрично — `cmd->execute()`, команда возвращается в `history_`.

#### Поиск и деревья
- `find_by_article_bst` → `sku_tree_.find(SkuRecord{article, nullptr})` (для поиска нужен только ключ); вернёт `component` или `nullptr`.
- `find_by_article` — то же, но бросает `NotFoundException` (использует `edit_item`).
- `display_sku_tree(os)` / `display_category_tree(id, os)` — заголовок, `tree.print(os)`, счётчик узлов; `category_tree_metric_name(id)` — подпись ключа дерева (DPI/Price/Refresh Rate/Clock Speed/Capacity).

#### Выборки (все возвращают `vector<const Component*>` — невладеющие указатели)
- `all()`, `filter_by_category(id)`, `filter_by_department(dept)`, `filter_low_stock(threshold)` (`quantity ≤ threshold`);
- `search_by_manufacturer/name(text)` — подстрока без учёта регистра (`lower` + `find`);
- `search_by_price(lo, hi)` — диапазон, при `lo > hi` → `ValidationException`;
- **`filter_by_attributes(FilterCriteria)`** — комбинированная фильтрация. Сначала `check_bounds` (универсальная лямбда `auto lo, auto hi` проверяет, что `min ≤ max` для каждой пары). Потом по каждому товару последовательно: если критерий задан и товар не подходит → `continue`. Для специфичных атрибутов используется `dynamic_cast`: например, при заданном диапазоне DPI товар должен быть `Mouse` (`!m ||...` → отсеять). Для `connection` — `PeripheralDevice`, для TDP — `InternalHardware` (общий предок Processor и RAM), для остальных — конкретные классы. Критерии объединяются по **И**.

#### `sorted(key, own_algorithm)`
```cpp
auto view = all();                                   // копия указателей, оригинал не трогаем
auto less = [key](const Component* a, const Component* b) {
    switch (key) { case Price: return a->price() < b->price(); ... }
};
if (own_algorithm) sort_own(view.begin(), view.end(), less);
else               std::sort(view.begin(), view.end(), less);
return view;
```
Метод `const`; порядок в `items_` не меняется (сортируется только «представление»).

#### `write_report(file)`
Открывает файл с `trunc`, пишет шапку, таблицу (`No`, SKU, Name, Manufacturer, Qty, Total Val), итог: `std::accumulate(items_.data(), items_.data()+size, 0.0, lambda)` — суммирует `total()` всех товаров; строка «Total Inventory Units … Gross Valuation: $…».

#### Свободные функции
- **`print_table(os, list)`** — пустой список → «No matching records»; иначе группирует по `category_id` в `map<int, vector<const Component*>>`, для каждой группы заголовок категории, шапка (`group.front()->print_header(os)` — **виртуальный вызов**, шапка зависит от типа), разделитель из 85 `-`, строки (`print_row` — виртуальный); товары с остатком ≤ порога — **красным**.
- **`print_card(os, item)`** — карточка с рамкой (Unicode box-drawing), поля SKU/Category/Manufacturer/Price/Stock (`[LOW STOCK!]`)/Total.

### 6.15. `ConsoleUI.h/.cpp` — пользовательский интерфейс (`namespace cli`)

В `.h` также: `struct EndOfInput {}` и `enum class Role { Admin = 1, User = 2 }`.

| Функция | Назначение |
|---------|-----------|
| `read_line(prompt)` | вывод приглашения; `getline(cin)`; при EOF → `throw EndOfInput{}`; возвращает `trim` |
| `read_int(prompt, lo, hi)` | цикл до корректного ввода: `parse_int` + `check_range`; ошибка — красное сообщение и повтор |
| `read_double(prompt)` | то же для double |
| `choose_category(mgr)` | печатает список категорий, читает ID (0 — отмена); несуществующий → сообщение и `0` |
| `show_filter_menu(mgr)` | подменю: 1 все, 2 по категории, 3 по отделу, 4 мало на складе, 5 многопараметрический фильтр |
| `search(mgr)` | 1 SKU (быстрый BST) → `print_card`; 2 производитель; 3 имя; 4 диапазон цены |
| `sort_menu(mgr)` | выбор ключа (1–4) и алгоритма (1 — свой, 2 — `std::sort`) → `mgr.sorted(...)` |
| `show_tree_menu(mgr)` | динамический список: 1 — SKU-дерево, далее по одному пункту на категорию |
| `add_item(mgr)` | диалог создания товара |
| `edit_item(mgr)` | диалог редактирования |
| `print_banner()` | заголовок программы |

**Многопараметрический фильтр (пункт 5)** подробно: пользователь вводит номера параметров (`1,5,6` или `5 9`); `std::replace` меняет запятые на пробелы; `istringstream` разбирает токены; `std::set<int> chosen` убирает повторы и упорядочивает; `0` — отмена. Затем лямбды `opt_int/opt_double` читают границы: пустой ввод → `-1` («не задан»). `switch` по каждому выбранному номеру заполняет соответствующее поле `FilterCriteria`. В конце — `print_table(cout, mgr.filter_by_attributes(f))`.

**`add_item`:**
1. `choose_category`; 0 — выход.
2. `ComponentFactory::create(cat)` — пустой объект нужного типа.
3. `set_id(mgr.next_id(cat))`, `set_article(read_line(...))` (ошибка SKU здесь не зациклена — исключение уйдёт в `main` и покажется как «Operation Failed»).
4. `names = item->field_names()` — **полиморфно** получаем список полей именно этого типа; для каждого `i` — цикл `while(true)`: `set_field(i+1, read_line(names[i] + ": "))`; `ValidationException` → красное сообщение и **повтор** того же поля; успех → `break`.
5. `mgr.add(std::move(item))` — владение переходит менеджеру; проверка уникальности SKU там.

То есть UI не знает, какие поля у мыши, а какие у RAM — это знает сам объект. Новый тип товара не потребует правок в `add_item`.

**`edit_item`:** читает SKU → `mgr.find_by_article` (иначе `NotFoundException`) → `print_card` → список `field_names()` с номерами → выбор поля (0 — отмена) → `mgr.edit(article, field, value)`.

### 6.16. `main.cpp` — точка входа

1. `dir = argc > 1 ? argv[1] : "data"` — каталог данных из аргумента командной строки.
2. `Logger::set_file(dir + "/logs.txt")`, создание `InventoryManager mgr(dir)`, баннер.
3. Внешний `try`:
   - `bad = mgr.load_all()` → предупреждение / «Database loaded successfully (N records)».
   - Выбор роли `read_int("Role: ", 1, 2)` → `static_cast<Role>`; `Logger::set_role(...)`; `admin = (role == Role::Admin)`.
   - `menu = build_menu()`.
   - **Главный цикл:** `menu.print(admin)`; `max_choice = admin ? MENU_MAX : menu.count(false)`; `action = read_int(..., MENU_EXIT, max_choice)`; `0` → `break`; иначе во внутреннем `try` — `menu.run(action, admin, mgr)`; `InventoryException` → красное «Operation Failed: …», цикл продолжается (программа не падает на ошибке пользователя).
   - При выходе: если админ и есть `modified()` — вопрос «сохранить?» (`y/Y` → `save_all`).
4. Внешние `catch`: `EndOfInput` (закрыт ввод) — мягкое завершение; `InventoryException` (например, нет `categories.txt`) — «Critical Error», `return 1`.

**`build_menu()`** (анонимный namespace) строит `Menu<InventoryManager>`:

| № (админ) | Пункт | Действие | Доступ |
|-----------|-------|----------|--------|
| 1 | Catalog & View Filters | `cli::show_filter_menu` | все |
| 2 | Search Items | `cli::search` | все |
| 3 | Sort Catalog | `cli::sort_menu` | все |
| 4 | Display BSTs | `cli::show_tree_menu` | все |
| 5 | Export Report | `write_report("inventory_report.txt")` | все |
| 6 | Add New Product | `cli::add_item` | admin |
| 7 | Edit Product | `cli::edit_item` | admin |
| 8 | Remove Product | `remove(read_line("Enter SKU..."))` | admin |
| 9 | Undo | `undo()` | admin |
| 10 | Redo | `redo()` | admin |
| 11 | Save | `save_all()` | admin |

Лямбда `done` (захват по значению) печатает зелёное подтверждение.

---

## 7. Сквозные сценарии

### 7.1. Запуск

```
main → Logger::set_file → InventoryManager(dir) → load_all()
     → [categories.txt → ComponentFactory::create(id) (проверка) → categories_]
     → [для каждой записи: create → deserialize (read_token/parse_*/set_* → check_range/check_text)
        → has_article (BST find) → sku_tree_.add + items_.push_back]
     → rebuild_tree → Logger::log
     → выбор роли → build_menu → цикл
```

### 7.2. Добавление товара (админ, пункт 6)

```
Menu::run → cli::add_item
  → choose_category → ComponentFactory::create(cat)
  → set_id(next_id) → set_article
  → for каждое поле field_names(): set_field(i+1, ввод)  [виртуально: Mouse::set_field → PeripheralDevice::set_field → Component::set_field]
  → InventoryManager::add:
        проверки → make_unique<AddCommand> → execute (push_back) → push_done
        → Logger::log, history_.push, redo_ очищен, modified_=true, rebuild_tree
```

### 7.3. Редактирование + Undo

```
edit_item → find_by_article (BST) → print_card → выбор поля
  → mgr.edit → index_of → EditCommand.execute: backup=clone(); set_field(...) ; old_=backup
  → push_done
Undo: undo() → history_.top → EditCommand.undo: items_[index_] = old_ → rebuild_tree → redo_.push
Redo: redo() → redo_.top → execute (снова backup+set_field) → history_.push
```

### 7.4. Удаление + Undo

`remove(SKU)` → `RemoveCommand(index_of)` → `erase(index)` → объект хранится в `removed_`. `undo` → `insert(index_, move(removed_))` — товар возвращается **на ту же позицию**.

### 7.5. Поиск по SKU

`cli::search → find_by_article_bst → sku_tree_.find(SkuRecord{sku, nullptr})` — по ключу `article` (`operator<`), O(log n) в среднем; найден → `print_card`.

### 7.6. Сортировка

`sort_menu → sorted(key, own) → all() (копия указателей) → sort_own | std::sort (с одной лямбдой-компаратором) → print_table`.

### 7.7. Сохранение/выход

`save_all` — перезапись файлов категорий (формат тот же, что при загрузке: `serialize` каждого товара + `\n`).

---

## 8. Карта «где какой метод используется»

| Метод / сущность | Определение | Кем вызывается / где применяется |
|------------------|-------------|----------------------------------|
| `Component::set_*` | `Component.cpp` | `deserialize`, `set_field`, `cli::add_item` (`set_id`, `set_article`) |
| `Component::set_field` (virtual) | `Component.cpp` и потомки | `cli::add_item`, `EditCommand::execute` |
| `Component::field_names` (virtual) | все уровни | `cli::add_item`, `cli::edit_item` |
| `Component::serialize` (virtual) | цепочка | `InventoryManager::save_all` |
| `Component::deserialize` (virtual) | цепочка | `InventoryManager::load_all` |
| `Component::print_header/row` | цепочка | `print_table` |
| `Component::clone` | каждый конкретный класс | `EditCommand::execute` (бэкап) |
| `Component::total` | `Component.h` | сортировка по `TotalValue`, отчёт, `print_card` |
| `Component::category_id` | потомки | `save_all`, `rebuild_tree`, `filter_by_category`, `print_table`, `next_id` |
| `Component::department` | `Peripheral/Internal` | `filter_by_department` |
| `ComponentFactory::create` | `ComponentFactory.cpp` | `load_all`, `cli::add_item` |
| `read_token` | `Component.cpp` | все `deserialize` |
| `check_range`, `check_text`, `parse_*`, `trim` | `validation.h` | сеттеры, `set_field`, UI, `split` |
| `VectorContainer::push_back` | `.tpp` | `AddCommand::execute`, `load_all` |
| `VectorContainer::insert` | `.tpp` | `RemoveCommand::undo` |
| `VectorContainer::erase` | `.tpp` | `RemoveCommand::execute`, `AddCommand::undo` |
| `VectorContainer::operator[]` | `.tpp` | `index_of`, `EditCommand`, циклы |
| `VectorContainer::data()` | `.tpp` | `std::accumulate` в отчёте |
| `BinaryTree::add` | `tree.tpp` | `rebuild_tree`, `load_all` |
| `BinaryTree::find` | `tree.tpp` | `has_article`, `find_by_article_bst` |
| `BinaryTree::print/size/isEmpty` | `tree.tpp` | `display_sku_tree`, `display_category_tree` |
| `BinaryTree::remove` | `tree.tpp` | демо `examples/algorithms.cpp` (в самой программе дерево пересобирается целиком; метод реализован как часть требований, описан в схеме приложения В) |
| `BinaryTree::printList` | `tree.tpp` | демо (in-order вывод) |
| `sort_own` | `Algorithms.h` | `InventoryManager::sorted` |
| `find_if_own`, `count_if_own` | `Algorithms.h` | демо `examples/algorithms.cpp` |
| `Menu::add/print/run/count` | `Menu.h` | `main.cpp` |
| `Logger::log` | `Logger.cpp` | `InventoryManager` (add/remove/edit через `push_done`, load/save/undo/redo/report) |

---

## 9. Сложность алгоритмов и тонкие места

| Операция | Сложность |
|----------|-----------|
| `push_back` | амортиз. O(1) |
| `insert/erase` в середину | O(n) |
| BST `add/find/remove` | O(log n) в среднем, O(n) худший (несбалансированное) |
| `rebuild_tree` | O(n log n) |
| `has_article` | O(log n) |
| `index_of` | O(n) |
| Фильтры/поиск | O(n) |
| `sort_own` | O(n²) |
| `std::sort` | O(n log n) |
| `load_all` | O(n log n) (проверка дубликатов через дерево) |

Что стоит знать (возможные «острые» вопросы):

1. **Деревья не балансируются.** Если SKU добавляются строго по возрастанию, дерево вырождается в список. Для учебных данных допустимо; улучшение — AVL/красно-чёрное.
2. **Деревья хранят невладеющие указатели** на объекты в `items_`. Объекты лежат в куче (`unique_ptr`), поэтому реаллокация массива указатели не ломает; но при `Edit→Undo` объект заменяется клоном — потому после каждой операции вызывается `rebuild_tree()` (иначе указатели «висели» бы).
3. **`VectorContainer` требует конструктор по умолчанию у `T`** (`new T[n]`), а `erase` обнуляет хвост `T()`. Для `unique_ptr` — `nullptr`.
4. **`std::out_of_range`** из контейнера не наследуется от `InventoryException` — при ошибке индекса он не будет пойман главным циклом. В нормальной работе индексы получаются из `index_of`, поэтому не возникает.
5. **Копирование `InventoryManager` фактически невозможно** (`unique_ptr` в стеках и контейнере) — это нормально, менеджер единственный.
6. **Selection sort неустойчив**: равные по ключу товары могут поменяться местами; `std::sort` тоже неустойчив. Для устойчивости нужен `std::stable_sort`.
7. **Права доступа** реализованы на уровне меню (скрытие пунктов), а не внутри `InventoryManager` — для консольной учебной программы достаточно.
8. `Component` объявляет копирование `= default`, но перемещение не объявлено — копирование используется в `clone()` (`make_unique<Mouse>(*this)`).

---

## 10. Вопросы к защите

**Почему виртуальный деструктор?** Объекты удаляются через `unique_ptr<Component>` → без `virtual` деструктор потомка не вызвался бы (UB, утечка).

**Зачем `clone()`?** Копирование через указатель на базовый класс невозможно (тип неизвестен) — виртуальный конструктор копирования (Prototype). Используется для бэкапа в `EditCommand`.

**Чем `Component` отличается от `PeripheralDevice`?** Оба абстрактные: `Component` — общие поля, `PeripheralDevice` — добавляет интерфейс подключения и отдел; конкретные классы реализуют `category_id`, `clone` и свои поля.

**Как работает Undo?** Паттерн «Команда»: каждая операция — объект с `execute/undo`; выполненные лежат в `std::stack history_`; `undo` снимает вершину, вызывает `undo()`, кладёт в `redo_`. Новая операция очищает `redo_`.

**Почему `EditCommand` делает клон до `set_field`?** Чтобы при исключении валидации состояние не изменилось (строгая гарантия) и чтобы было что восстановить при Undo.

**Зачем `rebuild_tree` после каждого изменения?** Деревья — индекс с невладеющими указателями; пересборка гарантирует соответствие данных и индекса (простота важнее скорости для учебного объёма).

**Почему `MetricRecord` сравнивается по (metric, article)?** Чтобы товары с одинаковой характеристикой не считались дубликатами и все попали в дерево.

**Что такое RAII в проекте?** `unique_ptr`, деструктор `VectorContainer` (`delete[]`), `BinaryTree::~BinaryTree` (`clear`), `std::ifstream/ofstream` закрываются автоматически.

**Зачем шаблон `Menu<Context>`?** Отделить логику меню (нумерация, роли, диспетчеризация) от конкретных действий; действия — лямбды над контекстом.

**Зачем `utf8_length`?** Лимит длины в символах, а не в байтах (кириллица — 2 байта).

**Почему `inline` в заголовках?** Функции/константы определены в `.h`, который включается в несколько `.cpp` — `inline` разрешает множественные идентичные определения (ODR).

**Какие STL-контейнеры и алгоритмы использованы?** `vector`, `map`, `stack`, `set`, `array`, `string`, `function`; `sort`, `find`, `transform`, `replace`, `accumulate`; `unique_ptr`, `make_unique`, `exchange`, `move`.

---

*Документ сгенерирован по исходникам в `src/`. При изменении кода обновляйте разделы 6 и 8.*
