#include "ConsoleUI.h"
#include "InventoryManager.h"
#include "Logger.h"
#include "constants.h"
#include "exceptions.h"
#include <iostream>
#include <string>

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

        // Галоўны цыкл апрацоўкі каманд меню з лакальным перахопам памылак.
        while (true)
        {
            cli::print_menu(role);
            int max_choice = (role == Role::Admin) ? 10 : 5;
            int action = cli::read_int("\nSelect Action: ", MENU_EXIT, max_choice);
            if (action == MENU_EXIT)
                break;

            try
            {
                switch (action)
                {
                case 1: cli::show_filter_menu(mgr); break;
                case 2: cli::search(mgr); break;
                case 3: cli::sort_menu(mgr); break;
                case 4: mgr.display_sku_tree(std::cout); break;
                case 5: mgr.write_report("inventory_report.txt");
                        std::cout << UI::GREEN << "Report saved to inventory_report.txt\n" << UI::RESET;
                        break;
                case 6: cli::add_item(mgr); break;
                case 7: cli::edit_item(mgr); break;
                case 8: mgr.remove(cli::read_line("Enter SKU to remove: "));
                        std::cout << UI::GREEN << "Product removed.\n" << UI::RESET;
                        break;
                case 9: mgr.undo();
                        std::cout << UI::GREEN << "Previous action reverted.\n" << UI::RESET;
                        break;
                case 10: mgr.save_all();
                         std::cout << UI::GREEN << "All files saved to disk.\n" << UI::RESET;
                         break;
                default: break;
                }
            }
            catch (const InventoryException& e)
            {
                std::cout << UI::RED << "Operation Failed: " << e.what() << UI::RESET << '\n';
            }
        }

        // Прапанова захаваць змены перад выхадам пры наяўнасці мадыфікацый.
        if (role == Role::Admin && mgr.modified())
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
