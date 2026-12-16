#include "ConsoleUI.h"
#include "ComponentFactory.h"
#include "constants.h"
#include "exceptions.h"
#include "validation.h"
#include <algorithm>
#include <iostream>
#include <set>
#include <sstream>

namespace cli
{
std::string read_line(const std::string& prompt)
{
    std::cout << UI::WHITE << prompt << UI::RESET;
    std::string s;
    if (!std::getline(std::cin, s))     // Кантроль закрыцця ўваходнага патоку.
        throw EndOfInput{};
    return trim(s);                     // Вяртанне радка без крайніх прабелаў.
}

int read_int(const std::string& prompt, int lo, int hi)
{
    while (true)                                // Паўтор запыту да карэктнага ўводу цэлага ліку.
    {
        try
        {
            int v = parse_int(read_line(prompt), "Input");
            check_range(v, lo, hi, "Input");    // Праверка прыналежнасці дыяпазону [lo, hi].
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
    while (true)    // Паўтор запыту да карэктнага рэчаіснага ліку.
    {
        try { return parse_double(read_line(prompt), "Input"); }
        catch (const ValidationException& e) { std::cout << UI::RED << "Error: " << e.what() << UI::RESET << '\n'; }
    }
}

int choose_category(const InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\nAvailable Categories:\n" << UI::RESET;
    for (const auto& [id, info] : mgr.categories())     // Вывад спіса даступных катэгорый.
        std::cout << "  [" << id << "] " << info.name << '\n';
    int id = read_int("Select category ID (0 to cancel): ", 0, 99);
    if (id != 0 && !mgr.categories().count(id))         // Праверка існавання абранай катэгорыі.
    {
        std::cout << UI::RED << "Category does not exist.\n" << UI::RESET;
        return 0;
    }
    return id;
}

static void show_result(InventoryManager& mgr, std::vector<const Component*> list)
{
    print_table(std::cout, list);           // Вывад вынікаў у таблічным выглядзе.
    mgr.set_selection(std::move(list));     // Захаванне вынікаў як бягучай выбаркі.
}

static bool read_criteria(const InventoryManager& mgr, FilterCriteria& f)
{
    {
        std::cout << UI::CYAN << "\n--- Multi-Parameter Attribute Filter ---\n" << UI::RESET;
        std::cout << "Available filter parameters:\n";
        std::cout << "  [1]  Category (";
        bool first_cat = true;
        for (const auto& [id, info] : mgr.categories())     // Вывад даведкі па кодах катэгорый.
        {
            if (!first_cat) std::cout << ", ";
            std::cout << id << "=" << info.name;
            first_cat = false;
        }
        std::cout << ")\n"
                  << "  [2]  ID\n"
                  << "  [3]  SKU\n"
                  << "  [4]  Product Name\n"
                  << "  [5]  Manufacturer\n"
                  << "  [6]  Price Range ($)\n"
                  << "  [7]  Stock Range\n"
                  << "  [8]  Interface (Peripherals: USB / Wireless / HDMI / DisplayPort)\n"
                  << "  [9]  DPI Range (Mice)\n"
                  << "  [10] Switch Type (Keyboards)\n"
                  << "  [11] Refresh Rate Range in Hz (Monitors)\n"
                  << "  [12] TDP Range in Watts (Internals)\n"
                  << "  [13] Clock Speed Range in MHz (Processors)\n"
                  << "  [14] RAM Capacity Range in GB (RAM)\n";

        std::string sel = read_line("Select parameter numbers to filter by (e.g. 1,5,6 or 5 9; 0 to cancel): ");
        if (sel.empty() || sel == "0")
            return false;   // Адмена фільтрацыі карыстальнікам.

        std::replace(sel.begin(), sel.end(), ',', ' ');     // Падтрымка падзелу нумароў коскай і прабелам.
        std::istringstream sel_ss(sel);
        std::set<int> chosen;
        std::string tok;
        while (sel_ss >> tok)                               // Разбор і валідацыя абраных нумароў параметраў.
        {
            int p = parse_int(tok, "Parameter number");
            if (p == 0)
                return false;
            check_range(p, 1, 14, "Parameter number");
            chosen.insert(p);
        }
        if (chosen.empty())
            return false;

        auto opt_int = [](const std::string& prompt, const char* label) -> int
        {
            std::string s = read_line(prompt);
            return s.empty() ? -1 : parse_int(s, label);        // Пусты ўвод азначае адсутнасць абмежавання.
        };
        auto opt_double = [](const std::string& prompt, const char* label) -> double
        {
            std::string s = read_line(prompt);
            return s.empty() ? -1.0 : parse_double(s, label);   // Пусты ўвод азначае адсутнасць абмежавання.
        };

        for (int p : chosen)            // Паслядоўны запыт значэнняў для кожнага параметра.
        {
            switch (p)
            {
            case 1:
            {
                std::string raw = read_line("Category ID(s) (e.g. 1 or 1,2): ");
                std::replace(raw.begin(), raw.end(), ',', ' ');
                std::istringstream ss(raw);
                std::string cid_tok;
                while (ss >> cid_tok)   // Разбор спіса ідэнтыфікатараў катэгорый.
                {
                    int id = parse_int(cid_tok, "Category ID");
                    if (!mgr.categories().count(id))
                        throw NotFoundException("Category does not exist: " + cid_tok);
                    f.category_ids.push_back(id);
                }
                break;
            }
            case 2:
                f.id = parse_int(read_line("ID: "), "ID");
                break;
            case 3:
                f.article = read_line("SKU contains: ");
                break;
            case 4:
                f.name = read_line("Product Name contains: ");
                break;
            case 5:
                f.manufacturer = read_line("Manufacturer contains: ");
                break;
            case 6:
                f.min_price = opt_double("Min Price ($) (Enter for any): ", "Min Price");
                f.max_price = opt_double("Max Price ($) (Enter for any): ", "Max Price");
                break;
            case 7:
                f.min_qty = opt_int("Min Stock (Enter for any): ", "Min Stock");
                f.max_qty = opt_int("Max Stock (Enter for any): ", "Max Stock");
                break;
            case 8:
                f.connection = read_line("Interface contains (USB / Wireless / HDMI / DisplayPort): ");
                break;
            case 9:
                f.min_dpi = opt_int("Min DPI (Enter for any): ", "Min DPI");
                f.max_dpi = opt_int("Max DPI (Enter for any): ", "Max DPI");
                break;
            case 10:
                f.switch_type = read_line("Switch Type contains: ");
                break;
            case 11:
                f.min_refresh = opt_int("Min Refresh Rate in Hz (Enter for any): ", "Min Refresh Rate");
                f.max_refresh = opt_int("Max Refresh Rate in Hz (Enter for any): ", "Max Refresh Rate");
                break;
            case 12:
                f.min_tdp = opt_int("Min TDP in W (Enter for any): ", "Min TDP");
                f.max_tdp = opt_int("Max TDP in W (Enter for any): ", "Max TDP");
                break;
            case 13:
                f.min_clock = opt_int("Min Clock Speed in MHz (Enter for any): ", "Min Clock Speed");
                f.max_clock = opt_int("Max Clock Speed in MHz (Enter for any): ", "Max Clock Speed");
                break;
            case 14:
                f.min_capacity = opt_int("Min RAM Capacity in GB (Enter for any): ", "Min RAM Capacity");
                f.max_capacity = opt_int("Max RAM Capacity in GB (Enter for any): ", "Max RAM Capacity");
                break;
            default:
                break;
            }
        }
        return true;
    }
}

void show_filter_menu(InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\n--- View & Filtering Options ---\n" << UI::RESET;
    std::cout << "1. Display All Items\n"
              << "2. Filter by Category (Mouse, RAM, etc.)\n"
              << "3. Filter by Department (Peripherals vs Internals)\n"
              << "4. View Low Stock Items (<= " << LOW_STOCK_THRESHOLD << " units)\n"
              << "5. Filter by Any Attributes (Multi-Parameter Filter)\n";
    int choice = read_int("Select view filter (0 to cancel): ", 0, 5);                                          // Выбар рэжыму прагляду або фільтра.
    switch (choice)
    {
    case 1:
        show_result(mgr, mgr.all());                                                                            // Вывад усяго каталога тавараў.
        break;
    case 2:
    {
        int cat = choose_category(mgr);
        if (cat != 0)
            show_result(mgr, mgr.filter_by_category(cat));                                                      // Фільтрацыя па абранай катэгорыі.
        break;
    }
    case 3:
    {
        std::cout << "1. Peripherals (Mouse, Keyboard, Monitor)\n2. Internal Hardware (CPU, RAM)\n";
        int dept = read_int("Choose department: ", 1, 2);
        show_result(mgr, mgr.filter_by_department(dept == 1 ? Department::Peripheral : Department::Internal));  // Фільтрацыя па аддзеле.
        break;
    }
    case 4:
        std::cout << UI::YELLOW << "\nItems needing restock:\n" << UI::RESET;
        show_result(mgr, mgr.filter_low_stock(LOW_STOCK_THRESHOLD));                                            // Фільтрацыя тавараў з малым астаткам.
        break;
    case 5:
    {
        FilterCriteria f;
        if (read_criteria(mgr, f))
            show_result(mgr, mgr.filter_by_attributes(f));                                                      // Прымяненне камбінаванага фільтра.
        break;
    }
    default:
        break;
    }
}

void search(InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\n--- Search Catalog ---\n" << UI::RESET;
    std::cout << "1. Fast BST Lookup by SKU / Article\n"
              << "2. Search by Manufacturer\n"
              << "3. Search by Name (Substring)\n"
              << "4. Search by Price Range\n";
    int kind = read_int("Select search criteria (0 to cancel): ", 0, 4);            // Выбар крытэрыю пошуку.
    switch (kind)
    {
    case 1:
    {
        std::string sku = read_line("Enter SKU: ");
        const Component* found = mgr.find_by_article_bst(sku);                      // Хуткі пошук артыкула праз БДП.
        if (found)
        {
            print_card(std::cout, *found);
            mgr.set_selection({found});                                             // Захаванне знойдзенага тавару ў выбарцы.
        }
        else
            std::cout << UI::RED << "No product found with SKU: " << sku << UI::RESET << '\n';
        break;
    }
    case 2:
        show_result(mgr, mgr.search_by_manufacturer(read_line("Manufacturer: ")));  // Пошук па вытворцу.
        break;
    case 3:
        show_result(mgr, mgr.search_by_name(read_line("Name keyword: ")));          // Пошук па падрадку назвы.
        break;
    case 4:
    {
        double lo = read_double("Min Price ($): ");
        double hi = read_double("Max Price ($): ");
        show_result(mgr, mgr.search_by_price(lo, hi));                              // Пошук у зададзеным дыяпазоне кошту.
        break;
    }
    default: break;
    }
}

void sort_menu(const InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\n--- Sort Catalog ---\n" << UI::RESET;
    std::cout << "1. Sort by Price\n2. Sort by Name\n3. Sort by Quantity\n4. Sort by Total Value\n";
    int key = read_int("Select sort key (0 to cancel): ", 0, 4);    // Выбар ключа сартавання.
    if (key == 0) return;

    std::cout << "1. Ascending (small to big)\n2. Descending (big to small)\n";
    int order = read_int("Choose order: ", 1, 2);                                               // Выбар парадку сартавання.
    std::cout << "1. Custom Selection Sort (Algorithm requirement)\n2. Standard std::sort\n";
    int method = read_int("Choose algorithm: ", 1, 2);                                          // Выбар уласнага або стандартнага алгарытму.
    print_table(std::cout, mgr.sorted(static_cast<SortKey>(key), method == 1, order == 1));     // Вывад адсартаванага каталога.
}

void show_tree_menu(const InventoryManager& mgr)
{
    std::cout << UI::CYAN << "\n--- Binary Search Trees ---\n" << UI::RESET;
    std::cout << "1. Global SKU Index Tree (all products, sorted by SKU)\n";

    std::vector<int> cat_ids;
    int option = 2;
    for (const auto& [id, info] : mgr.categories())     // Пабудова спіса даступных дрэў па катэгорыях.
    {
        std::cout << option++ << ". " << info.name << " Tree (sorted by "
                  << InventoryManager::category_tree_metric_name(id) << ")\n";
        cat_ids.push_back(id);
    }

    int choice = read_int("Select tree to display (0 to cancel): ", 0, static_cast<int>(cat_ids.size()) + 1);
    if (choice == 0)
        return;
    if (choice == 1)
        mgr.display_sku_tree(std::cout);                                                    // Вывад глабальнага дрэва па артыкулах.
    else
        mgr.display_category_tree(cat_ids[static_cast<size_t>(choice - 2)], std::cout);     // Вывад дрэва абранай катэгорыі.
}

void selection_menu(InventoryManager& mgr)
{
    if (!mgr.has_selection())   // Праверка наяўнасці актыўнай выбаркі.
    {
        std::cout << UI::YELLOW << "No active selection. Run a filter or search first.\n" << UI::RESET;
        return;
    }

    while (true)                                                                        // Цыкл аперацый над бягучай выбаркай.
    {
        std::cout << UI::CYAN << "\n--- Current Selection (" << mgr.selection().size() << " items) ---\n" << UI::RESET;
        std::cout << "1. Show Selection\n2. Sort Selection\n3. Refine with Additional Filter\n"
                  << "4. Export Selection to File\n5. Reset Selection\n";
        int choice = read_int("Select action (0 to go back): ", 0, 5);
        switch (choice)
        {
        case 1:
            print_table(std::cout, mgr.selection());                                    // Паўторны вывад бягучай выбаркі.
            break;
        case 2:
        {
            std::cout << "1. Price\n2. Name\n3. Quantity\n4. Total Value\n";
            int key = read_int("Select sort key (0 to cancel): ", 0, 4);
            if (key == 0) break;
            std::cout << "1. Ascending (small to big)\n2. Descending (big to small)\n";
            int order = read_int("Choose order: ", 1, 2);                               // Выбар парадку сартавання.
            std::cout << "1. Custom Selection Sort\n2. Standard std::sort\n";
            int method = read_int("Choose algorithm: ", 1, 2);
            mgr.sort_selection(static_cast<SortKey>(key), method == 1, order == 1);     // Сартаванне бягучай выбаркі.
            print_table(std::cout, mgr.selection());
            break;
        }
        case 3:
        {
            FilterCriteria f;
            if (read_criteria(mgr, f))
            {
                mgr.refine_selection(f);                                                // Удакладненне выбаркі дадатковым фільтрам.
                print_table(std::cout, mgr.selection());
            }
            break;
        }
        case 4:
        {
            std::string file = read_line("File name (Enter for selection_report.txt): ");
            if (file.empty())
                file = "selection_report.txt";
            mgr.write_report(file, mgr.selection());                                    // Экспарт выбаркі ў тэкставы файл.
            std::cout << UI::GREEN << "Selection saved to " << file << "\n" << UI::RESET;
            break;
        }
        case 5:
            mgr.clear_selection();                                                      // Скід актыўнай выбаркі.
            std::cout << UI::GREEN << "Selection reset.\n" << UI::RESET;
            return;
        default:
            return;
        }
    }
}

void add_item(InventoryManager& mgr)
{
    int cat = choose_category(mgr);     // Выбар катэгорыі для новага тавару.
    if (cat == 0) return;

    auto item = ComponentFactory::create(cat);  // Стварэнне аб'екта патрэбнага класа праз фабрыку.
    item->set_id(mgr.next_id(cat));             // Прызначэнне наступнага свабоднага ID.
    item->set_article(read_line("Enter Unique SKU: "));

    auto names = item->field_names();
    for (size_t i = 0; i < names.size(); ++i)   // Пакрокавы ўвод і валідацыя ўсіх палёў тавару.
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

    mgr.add(std::move(item));   // Даданне створанага тавару ў менеджар.
    std::cout << UI::GREEN << "Item added successfully.\n" << UI::RESET;
}

void edit_item(InventoryManager& mgr)
{
    std::string article = read_line("Enter SKU to edit: ");
    const Component& item = mgr.find_by_article(article);   // Пошук тавару па артыкуле.
    print_card(std::cout, item);

    auto names = item.field_names();
    for (size_t i = 0; i < names.size(); ++i)   // Вывад спіса рэдагуемых палёў тавару.
        std::cout << "  [" << i + 1 << "] " << names[i] << '\n';
    int field = read_int("Select field to modify (0 to cancel): ", 0, static_cast<int>(names.size()));
    if (field == 0) return;

    mgr.edit(article, field, read_line("Enter new value: "));   // Прымяненне змены з падтрымкай адмены.
    std::cout << UI::GREEN << "Item updated successfully.\n" << UI::RESET;
}

void print_banner()
{
    std::cout << UI::CYAN << UI::BOLD;  // Вывад каляровага загалоўка праграмы.
    std::cout << "=====================================================\n";
    std::cout << "     PC HARDWARE INVENTORY & WAREHOUSE SYSTEM        \n";
    std::cout << "=====================================================\n";
    std::cout << UI::RESET;
}
}
