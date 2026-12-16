#pragma once
#include <string_view>

namespace UI {                                                  // Каляровыя коды ANSI для афармлення кансолі.
    inline constexpr std::string_view RESET   = "\033[0m";      // Скід колеру і стылю тэксту.
    inline constexpr std::string_view BOLD    = "\033[1m";      // Паўтлустае напісанне тэксту.
    inline constexpr std::string_view RED     = "\033[31m";     // Чырвоны колер для памылак.
    inline constexpr std::string_view GREEN   = "\033[32m";     // Зялёны колер для паспяховых аперацый.
    inline constexpr std::string_view YELLOW  = "\033[33m";     // Жоўты колер для папярэджанняў.
    inline constexpr std::string_view BLUE    = "\033[34m";     // Сіні колер афармлення.
    inline constexpr std::string_view MAGENTA = "\033[35m";     // Пурпурны колер афармлення.
    inline constexpr std::string_view CYAN    = "\033[36m";     // Блакітны колер для загалоўкаў.
    inline constexpr std::string_view WHITE   = "\033[37m";     // Белы колер для запытаў уводу.
    inline constexpr std::string_view GRAY    = "\033[90m";     // Шэры колер для другаснага тэксту.
}

inline constexpr int MENU_EXIT = 0;     // Код выхаду з галоўнага меню.
inline constexpr int MENU_MAX  = 12;    // Максімальны нумар пункта меню.

inline constexpr int ARTICLE_LEN = 16;  // Максімальная даўжыня артыкула ў сімвалах.
inline constexpr int NAME_LEN    = 32;  // Максімальная даўжыня назвы і вытворцы.

inline constexpr double MIN_PRICE = 0.01;           // Мінімальна дапушчальны кошт тавару.
inline constexpr double MAX_PRICE = 1'000'000.0;    // Максімальна дапушчальны кошт тавару.
inline constexpr int MIN_QUANTITY = 0;              // Мінімальная колькасць тавару на складзе.
inline constexpr int MAX_QUANTITY = 100'000; // Максімальная колькасць тавару на складзе.

inline constexpr int MIN_DPI      = 100, MAX_DPI      = 100'000; // Дыяпазон адчувальнасці мышы (DPI).
inline constexpr int MIN_REFRESH  = 30,  MAX_REFRESH  = 1000;   // Дыяпазон частаты абнаўлення манітора (Гц).
inline constexpr int MIN_TDP      = 1,   MAX_TDP      = 1000;   // Дыяпазон цеплавыдзялення TDP (Вт).
inline constexpr int MIN_CLOCK    = 500, MAX_CLOCK    = 8000;   // Дыяпазон тактавай частаты працэсара (МГц).
inline constexpr int MIN_CAPACITY = 1,   MAX_CAPACITY = 1024;   // Дыяпазон аб'ёму аператыўнай памяці (ГБ).

inline constexpr int CAT_MOUSE     = 1;     // Ідэнтыфікатар катэгорыі «Мышы».
inline constexpr int CAT_KEYBOARD  = 2;     // Ідэнтыфікатар катэгорыі «Клавіятуры».
inline constexpr int CAT_MONITOR   = 3;     // Ідэнтыфікатар катэгорыі «Маніторы».
inline constexpr int CAT_PROCESSOR = 4;     // Ідэнтыфікатар катэгорыі «Працэсары».
inline constexpr int CAT_RAM       = 5;     // Ідэнтыфікатар катэгорыі «Аператыўная памяць».

inline constexpr int LOW_STOCK_THRESHOLD = 5;   // Парог папярэджання аб малым астатку.
