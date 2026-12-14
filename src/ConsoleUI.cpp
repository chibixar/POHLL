#include "ConsoleUI.h"
#include "ComponentFactory.h"
#include "constants.h"
#include "exceptions.h"
#include "validation.h"
#include <algorithm>
#include <iostream>
#include <sstream>

namespace cli
{
// Чытанне радка з кансолі з кантролем закрыцця ўваходнага патоку.
std::string read_line(const std::string& prompt)
{
    std::cout << UI::WHITE << prompt << UI::RESET;
    std::string s;
    if (!std::getline(std::cin, s))
        throw EndOfInput{};
    return trim(s);
}

// Цыклічны запыт цэлага ліку ў зададзеным дыяпазоне да карэктнага ўводу.
int read_int(const std::string& prompt, int lo, int hi)
{
    while (true)
    {
        try
        {
            int v = parse_int(read_line(prompt), "Input");
            check_range(v, lo, hi, "Input");
            return v;
        }
        catch (const ValidationException& e)
        {
            std::cout << UI::RED << "Error: " << e.what() << UI::RESET << '\n';
        }
    }
}

double read_double(const std::string& prompt)
{
    while (true)
    {
        try { return parse_double(read_line(prompt), "Input"); }
        catch (const ValidationException& e) { std::cout << UI::RED << "Error: " << e.what() << UI::RESET << '\n'; }
    }
}

int choose_category(const InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\nAvailable Categories:\n" << UI::RESET;
    for (const auto& [id, info] : mgr.categories())
        std::cout << "  [" << id << "] " << info.name << '\n';
    int id = read_int("Select category ID (0 to cancel): ", 0, 99);
    if (id != 0 && !mgr.categories().count(id))
    {
        std::cout << UI::RED << "Category does not exist.\n" << UI::RESET;
        return 0;
    }
    return id;
}

// Падменю прагляду ўсяго каталога і фільтрацыі па катэгорыі, аддзеле, астатку або атрыбутах.
void show_filter_menu(const InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\n--- View & Filtering Options ---\n" << UI::RESET;
    std::cout << "1. Display All Items\n"
              << "2. Filter by Category (Mouse, RAM, etc.)\n"
              << "3. Filter by Department (Peripherals vs Internals)\n"
              << "4. View Low Stock Items (<= " << LOW_STOCK_THRESHOLD << " units)\n"
              << "5. Filter by Any Attributes (Multi-Parameter Filter)\n";
    int choice = read_int("Select view filter (0 to cancel): ", 0, 5);
    switch (choice)
    {
    case 1:
        print_table(std::cout, mgr.all());
        break;
    case 2:
    {
        int cat = choose_category(mgr);
        if (cat != 0)
            print_table(std::cout, mgr.filter_by_category(cat));
        break;
    }
    case 3:
    {
        std::cout << "1. Peripherals (Mouse, Keyboard, Monitor)\n2. Internal Hardware (CPU, RAM)\n";
        int dept = read_int("Choose department: ", 1, 2);
        print_table(std::cout, mgr.filter_by_department(dept == 1 ? Department::Peripheral : Department::Internal));
        break;
    }
    case 4:
        std::cout << UI::YELLOW << "\nItems needing restock:\n" << UI::RESET;
        print_table(std::cout, mgr.filter_low_stock(LOW_STOCK_THRESHOLD));
        break;
    case 5:
    {
        std::cout << UI::CYAN << "\n--- Attribute Filter (press Enter to skip any field) ---\n" << UI::RESET;
        std::cout << "Categories (0 or Enter = any):";
        for (const auto& [id, info] : mgr.categories())
            std::cout << "  [" << id << "] " << info.name;
        std::cout << "\n";

        FilterCriteria f;
        std::string raw = read_line("Category ID(s) (e.g. 1 or 1,2; 0 or Enter for any): ");
        if (!raw.empty() && raw != "0")
        {
            std::replace(raw.begin(), raw.end(), ',', ' ');
            std::istringstream ss(raw);
            std::string tok;
            while (ss >> tok)
            {
                int id = parse_int(tok, "Category ID");
                if (id == 0)
                {
                    f.category_ids.clear();
                    break;
                }
                if (!mgr.categories().count(id))
                    throw NotFoundException("Category does not exist: " + tok);
                f.category_ids.push_back(id);
            }
        }

        auto opt_int = [](const std::string& prompt, const char* label) -> int
        {
            std::string s = read_line(prompt);
            return s.empty() ? -1 : parse_int(s, label);
        };
        auto opt_double = [](const std::string& prompt, const char* label) -> double
        {
            std::string s = read_line(prompt);
            return s.empty() ? -1.0 : parse_double(s, label);
        };
        auto has_cat = [&](int cat_id)
        {
            return f.category_ids.empty() ||
                   std::find(f.category_ids.begin(), f.category_ids.end(), cat_id) != f.category_ids.end();
        };

        f.id           = opt_int("ID: ", "ID");
        f.article      = read_line("SKU contains: ");
        f.name         = read_line("Product Name contains: ");
        f.manufacturer = read_line("Manufacturer contains: ");
        f.min_price    = opt_double("Min Price ($): ", "Min Price");
        f.max_price    = opt_double("Max Price ($): ", "Max Price");
        f.min_qty      = opt_int("Min Stock: ", "Min Stock");
        f.max_qty      = opt_int("Max Stock: ", "Max Stock");

        if (has_cat(CAT_MOUSE) || has_cat(CAT_KEYBOARD) || has_cat(CAT_MONITOR))
            f.connection = read_line("Interface contains (USB / Wireless / HDMI / DisplayPort): ");
        if (has_cat(CAT_MOUSE))
        {
            f.min_dpi = opt_int("Min DPI: ", "Min DPI");
            f.max_dpi = opt_int("Max DPI: ", "Max DPI");
        }
        if (has_cat(CAT_KEYBOARD))
            f.switch_type = read_line("Switch Type contains: ");
        if (has_cat(CAT_MONITOR))
        {
            f.min_refresh = opt_int("Min Refresh Rate (Hz): ", "Min Refresh Rate");
            f.max_refresh = opt_int("Max Refresh Rate (Hz): ", "Max Refresh Rate");
        }
        if (has_cat(CAT_PROCESSOR) || has_cat(CAT_RAM))
        {
            f.min_tdp = opt_int("Min TDP (W): ", "Min TDP");
            f.max_tdp = opt_int("Max TDP (W): ", "Max TDP");
        }
        if (has_cat(CAT_PROCESSOR))
        {
            f.min_clock = opt_int("Min Clock Speed (MHz): ", "Min Clock Speed");
            f.max_clock = opt_int("Max Clock Speed (MHz): ", "Max Clock Speed");
        }
        if (has_cat(CAT_RAM))
        {
            f.min_capacity = opt_int("Min RAM Capacity (GB): ", "Min RAM Capacity");
            f.max_capacity = opt_int("Max RAM Capacity (GB): ", "Max RAM Capacity");
        }

        print_table(std::cout, mgr.filter_by_attributes(f));
        break;
    }
    default:
        break;
    }
}

// Падменю пошуку тавараў па артыкуле, вытворцу, назве і дыяпазоне кошту.
void search(const InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\n--- Search Catalog ---\n" << UI::RESET;
    std::cout << "1. Fast BST Lookup by SKU / Article\n"
              << "2. Search by Manufacturer\n"
              << "3. Search by Name (Substring)\n"
              << "4. Search by Price Range\n";
    int kind = read_int("Select search criteria (0 to cancel): ", 0, 4);
    switch (kind)
    {
    case 1:
    {
        std::string sku = read_line("Enter SKU: ");
        const Component* found = mgr.find_by_article_bst(sku);
        if (found)
            print_card(std::cout, *found);
        else
            std::cout << UI::RED << "No product found with SKU: " << sku << UI::RESET << '\n';
        break;
    }
    case 2:
        print_table(std::cout, mgr.search_by_manufacturer(read_line("Manufacturer: ")));
        break;
    case 3:
        print_table(std::cout, mgr.search_by_name(read_line("Name keyword: ")));
        break;
    case 4:
    {
        double lo = read_double("Min Price ($): ");
        double hi = read_double("Max Price ($): ");
        print_table(std::cout, mgr.search_by_price(lo, hi));
        break;
    }
    default: break;
    }
}

// Падменю выбару ключа і алгарытму сартавання каталога.
void sort_menu(const InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\n--- Sort Catalog ---\n" << UI::RESET;
    std::cout << "1. Sort by Price\n2. Sort by Name\n3. Sort by Quantity\n4. Sort by Total Value\n";
    int key = read_int("Select sort key (0 to cancel): ", 0, 4);
    if (key == 0) return;

    std::cout << "1. Custom Selection Sort (Algorithm requirement)\n2. Standard std::sort\n";
    int method = read_int("Choose algorithm: ", 1, 2);
    print_table(std::cout, mgr.sorted(static_cast<SortKey>(key), method == 1));
}

// Пакрокавы дыялог стварэння і валідацыі палёў новага тавару.
void add_item(InventoryManager& mgr)
{
    int cat = choose_category(mgr);
    if (cat == 0) return;

    auto item = ComponentFactory::create(cat);
    item->set_id(mgr.next_id(cat));
    item->set_article(read_line("Enter Unique SKU: "));

    auto names = item->field_names();
    for (size_t i = 0; i < names.size(); ++i)
    {
        while (true)
        {
            try
            {
                item->set_field(static_cast<int>(i) + 1, read_line(names[i] + ": "));
                break;
            }
            catch (const ValidationException& e)
            {
                std::cout << UI::RED << e.what() << UI::RESET << '\n';
            }
        }
    }

    mgr.add(std::move(item));
    std::cout << UI::GREEN << "Item added successfully.\n" << UI::RESET;
}

// Дыялог выбару і змянення асобнай характарыстыкі існуючага тавару.
void edit_item(InventoryManager& mgr)
{
    std::string article = read_line("Enter SKU to edit: ");
    const Component& item = mgr.find_by_article(article);
    print_card(std::cout, item);

    auto names = item.field_names();
    for (size_t i = 0; i < names.size(); ++i)
        std::cout << "  [" << i + 1 << "] " << names[i] << '\n';
    int field = read_int("Select field to modify (0 to cancel): ", 0, static_cast<int>(names.size()));
    if (field == 0) return;

    mgr.edit(article, field, read_line("Enter new value: "));
    std::cout << UI::GREEN << "Item updated successfully.\n" << UI::RESET;
}

void print_banner()
{
    std::cout << UI::CYAN << UI::BOLD;
    std::cout << "=====================================================\n";
    std::cout << "     PC HARDWARE INVENTORY & WAREHOUSE SYSTEM        \n";
    std::cout << "=====================================================\n";
    std::cout << UI::RESET;
}
}
