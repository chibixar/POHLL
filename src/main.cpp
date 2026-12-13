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
// Стварэнне галоўнага меню: агульныя пункты ідуць першымі, адміністрацыйныя -- пасля іх.
Menu<InventoryManager> build_menu()
{
    auto done = [](const char* text) { std::cout << UI::GREEN << text << UI::RESET << "\n"; };

    Menu<InventoryManager> menu("MAIN MENU");
    menu.add("Catalog & View Filters (Categories / Depts / Stock)", [](InventoryManager& m) { cli::show_filter_menu(m); });
    menu.add("Search Items (SKU, Name, Price, Brand)", [](InventoryManager& m) { cli::search(m); });
    menu.add("Sort Catalog (Custom vs STL)", [](InventoryManager& m) { cli::sort_menu(m); });
    menu.add("Display Article Binary Search Tree (Data Structure)", [](InventoryManager& m) { m.display_sku_tree(std::cout); });
    menu.add("Export Inventory Audit Report", [done](InventoryManager& m) {
        m.write_report("inventory_report.txt");
        done("Report saved to inventory_report.txt");
    });
    menu.add("Add New Product", [](InventoryManager& m) { cli::add_item(m); }, true);
    menu.add("Edit Product Details", [](InventoryManager& m) { cli::edit_item(m); }, true);
    menu.add("Remove Product", [done](InventoryManager& m) {
        m.remove(cli::read_line("Enter SKU to remove: "));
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
    // Ініцыялізацыя рабочага каталога даных і файла журналіравання.
    std::string dir = argc > 1 ? argv[1] : "data";
    Logger::set_file(dir + "/logs.txt");
    InventoryManager mgr(dir);

    cli::print_banner();

    try
    {
        size_t bad = mgr.load_all();
        if (bad > 0)
            std::cout << UI::YELLOW << "Warning: " << bad << " invalid records skipped during load.\n" << UI::RESET;
        else
            std::cout << UI::GREEN << "Database loaded successfully (" << mgr.size() << " records).\n" << UI::RESET;

        // Выбар ролі карыстальніка для вызначэння даступных аперацый.
        std::cout << "\nSelect Authentication Role:\n";
        std::cout << "  [1] Administrator (Full Management)\n";
        std::cout << "  [2] General User (Read-only)\n";
        Role role = static_cast<Role>(cli::read_int("Role: ", 1, 2));
        Logger::set_role(role == Role::Admin ? "Administrator" : "StandardUser");

        bool admin = (role == Role::Admin);
        Menu<InventoryManager> menu = build_menu();

        // Галоўны цыкл апрацоўкі каманд меню з лакальным перахопам памылак.
        while (true)
        {
            menu.print(admin);
            int max_choice = admin ? MENU_MAX : static_cast<int>(menu.count(false));
            int action = cli::read_int("\nSelect Action: ", MENU_EXIT, max_choice);
            if (action == MENU_EXIT)
                break;

            try
            {
                menu.run(action, admin, mgr);
            }
            catch (const InventoryException& e)
            {
                std::cout << UI::RED << "Operation Failed: " << e.what() << UI::RESET << '\n';
            }
        }

        // Прапанова захаваць змены перад выхадам пры наяўнасці мадыфікацый.
        if (admin && mgr.modified())
        {
            std::string ans = cli::read_line("Unsaved modifications exist. Save before exiting? (y/n): ");
            if (ans == "y" || ans == "Y")
            {
                mgr.save_all();
                std::cout << UI::GREEN << "Saved. Good bye!\n" << UI::RESET;
            }
        }
    }
    catch (const EndOfInput&)
    {
        std::cout << "\nInput stream closed. Program terminated.\n";
    }
    catch (const InventoryException& e)
    {
        std::cerr << UI::RED << "Critical Error: " << e.what() << UI::RESET << '\n';
        return 1;
    }

    return 0;
}
