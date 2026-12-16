#include "ConsoleUI.h"
#include "InventoryManager.h"
#include "Logger.h"
#include "Menu.h"
#include "constants.h"
#include "exceptions.h"
#include <iostream>
#include <string>

namespace
{
Menu<InventoryManager> build_menu()
{
    auto done = [](const char* text) { std::cout << UI::GREEN << text << UI::RESET << "\n"; };  // Вывад пацвярджэння аперацыі.

    Menu<InventoryManager> menu("MAIN MENU");                                                                                   // Ініцыялізацыя галоўнага меню праграмы.
    menu.add("Catalog & View Filters (Categories / Depts / Stock)", [](InventoryManager& m) { cli::show_filter_menu(m); });     // Агульныя пункты прагляду і фільтрацыі.
    menu.add("Search Items (SKU, Name, Price, Brand)", [](InventoryManager& m) { cli::search(m); });
    menu.add("Sort Catalog (Custom vs STL)", [](InventoryManager& m) { cli::sort_menu(m); });
    menu.add("Display Binary Search Trees (SKU / Per-Category)", [](InventoryManager& m) { cli::show_tree_menu(m); });
    menu.add("Export Inventory Audit Report", [done](InventoryManager& m) {
        m.write_report("inventory_report.txt");                                                                                 // Экспарт поўнай справаздачы ў файл.
        done("Report saved to inventory_report.txt");
    });
    menu.add("Work with Current Selection (Sort / Refine / Export)", [](InventoryManager& m) { cli::selection_menu(m); });
    menu.add("Add New Product", [](InventoryManager& m) { cli::add_item(m); }, true);                                           // Адміністрацыйныя пункты кіравання каталогам.
    menu.add("Edit Product Details", [](InventoryManager& m) { cli::edit_item(m); }, true);
    menu.add("Remove Product", [done](InventoryManager& m) {
        m.remove(cli::read_line("Enter SKU to remove: "));                                                                      // Выдаленне тавару па ўведзеным артыкуле.
        done("Product removed.");
    }, true);
    menu.add("Undo Last Action", [done](InventoryManager& m) { m.undo(); done("Previous action reverted."); }, true);
    menu.add("Redo Undone Action", [done](InventoryManager& m) { m.redo(); done("Undone action restored."); }, true);
    menu.add("Save Changes to Disk", [done](InventoryManager& m) { m.save_all(); done("All files saved to disk."); }, true);
    return menu;
}
}

int main(int argc, char* argv[])
{
    std::string dir = argc > 1 ? argv[1] : "data";  // Вызначэнне рабочага каталога даных.
    Logger::set_file(dir + "/logs.txt");            // Наладка шляху файла журналіравання.
    InventoryManager mgr(dir);                      // Стварэнне менеджара інвентару.

    cli::print_banner();    // Вывад загалоўка праграмы.

    try
    {
        size_t bad = mgr.load_all();    // Загрузка базы даных з дыска.
        if (bad > 0)
            std::cout << UI::YELLOW << "Warning: " << bad << " invalid records skipped during load.\n" << UI::RESET;
        else
            std::cout << UI::GREEN << "Database loaded successfully (" << mgr.size() << " records).\n" << UI::RESET;

        std::cout << "\nSelect Authentication Role:\n";                 // Запыт ролі доступу карыстальніка.
        std::cout << "  [1] Administrator (Full Management)\n";
        std::cout << "  [2] General User (Read-only)\n";
        Role role = static_cast<Role>(cli::read_int("Role: ", 1, 2));   // Счытванне абранай ролі.
        Logger::set_role(role == Role::Admin ? "Administrator" : "StandardUser");

        bool admin = (role == Role::Admin);
        Menu<InventoryManager> menu = build_menu();     // Фарміраванне меню з улікам ролі.

        while (true)    // Галоўны цыкл апрацоўкі каманд меню.
        {
            menu.print(admin);
            int max_choice = admin ? MENU_MAX : static_cast<int>(menu.count(false));
            int action = cli::read_int("\nSelect Action: ", MENU_EXIT, max_choice);
            if (action == MENU_EXIT)
                break;  // Выхад з галоўнага цыкла па камандзе.

            try
            {
                menu.run(action, admin, mgr);                                                   // Выкананне абранага пункта меню.
            }
            catch (const InventoryException& e)
            {
                std::cout << UI::RED << "Operation Failed: " << e.what() << UI::RESET << '\n';  // Лакальны вывад памылкі аперацыі.
            }
        }

        if (admin && mgr.modified())                                                    // Прапанова захаваць незахаваныя змены.
        {
            std::string ans = cli::read_line("Unsaved modifications exist. Save before exiting? (y/n): ");
            if (ans == "y" || ans == "Y")
            {
                mgr.save_all();                                                         // Захаванне ўсіх змен перад завяршэннем.
                std::cout << UI::GREEN << "Saved. Good bye!\n" << UI::RESET;
            }
        }
    }
    catch (const EndOfInput&)
    {
        std::cout << "\nInput stream closed. Program terminated.\n";                    // Карэктнае завяршэнне пры EOF.
    }
    catch (const InventoryException& e)
    {
        std::cerr << UI::RED << "Critical Error: " << e.what() << UI::RESET << '\n';    // Апрацоўка крытычнага выключэння.
        return 1;
    }

    return 0;
}
