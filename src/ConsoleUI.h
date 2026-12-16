#pragma once
#include "InventoryManager.h"
#include <string>

struct EndOfInput {};   // Сігнал завяршэння патоку ўводу.

enum class Role { Admin = 1, User = 2 };    // Роля карыстальніка для размежавання правоў доступу.

namespace cli                                               // Функцыі ўзаемадзеяння з карыстальнікам праз кансольнае меню.
{
std::string read_line(const std::string& prompt);           // Чытанне радка пасля падказкі.
int read_int(const std::string& prompt, int lo, int hi);    // Чытанне цэлага ліку ў межах [lo, hi].
double read_double(const std::string& prompt);              // Чытанне рэчаіснага ліку.

void print_banner();    // Вывад загалоўка праграмы.

int choose_category(const InventoryManager& mgr);   // Выбар катэгорыі тавараў.
void show_filter_menu(InventoryManager& mgr);       // Меню прагляду і фільтрацыі тавараў.
void search(InventoryManager& mgr);                 // Пошук тавару.
void selection_menu(InventoryManager& mgr);         // Меню выбаркі тавараў па ўмовах.
void sort_menu(const InventoryManager& mgr);        // Меню сартавання тавараў.
void show_tree_menu(const InventoryManager& mgr);   // Меню прагляду дрэва тавараў.
void add_item(InventoryManager& mgr);               // Даданне новага тавару.
void edit_item(InventoryManager& mgr);              // Рэдагаванне існуючага тавару.
}
