#pragma once
#include "InventoryManager.h"
#include <string>

// Сігнал завяршэння патоку ўводу.
struct EndOfInput {};

// Роля карыстальніка ў сістэме для размежавання правоў доступу.
enum class Role { Admin = 1, User = 2 };

// Функцыі ўзаемадзеяння з карыстальнікам праз кансольнае меню.
namespace cli
{
std::string read_line(const std::string& prompt);
int read_int(const std::string& prompt, int lo, int hi);
double read_double(const std::string& prompt);

void print_banner();

int choose_category(const InventoryManager& mgr);
void show_filter_menu(const InventoryManager& mgr);
void search(const InventoryManager& mgr);
void sort_menu(const InventoryManager& mgr);
void show_tree_menu(const InventoryManager& mgr);
void add_item(InventoryManager& mgr);
void edit_item(InventoryManager& mgr);
}
