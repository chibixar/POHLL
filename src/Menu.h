#pragma once
#include "constants.h"
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Шаблонны клас кансольнага меню: пункты звязваюць надпіс з дзеяннем над кантэкстам Context.
template <typename Context>
class Menu
{
public:
    using Action = std::function<void(Context&)>;

private:
    // Пункт меню з надпісам, дзеяннем і прыкметай даступнасці толькі адміністратару.
    struct Item
    {
        std::string title;
        Action action;
        bool admin_only;
    };

    std::string title_;       // Загаловак меню.
    std::vector<Item> items_; // Пункты ў парадку дадання.

    bool visible(const Item& item, bool admin) const { return admin || !item.admin_only; }

public:
    explicit Menu(std::string title) : title_(std::move(title)) {}

    // Даданне пункта; адміністрацыйныя пункты дадаюцца пасля агульных.
    void add(std::string title, Action action, bool admin_only = false)
    {
        items_.push_back(Item{std::move(title), std::move(action), admin_only});
    }

    // Колькасць пунктаў, даступных для ролі.
    size_t count(bool admin) const
    {
        size_t n = 0;
        for (const auto& item : items_)
            if (visible(item, admin))
                ++n;
        return n;
    }

    // Адлюстраванне даступных пунктаў з нумарацыяй і пунктам выхаду.
    void print(bool admin, std::ostream& os = std::cout) const
    {
        os << "\n" << UI::MAGENTA << UI::BOLD << title_ << UI::RESET << "\n";
        size_t number = 0;
        for (const auto& item : items_)
        {
            if (!visible(item, admin))
                continue;
            ++number;
            if (item.admin_only)
                os << UI::YELLOW;
            os << (number < 10 ? " " : "") << number << ". " << item.title << "\n";
            if (item.admin_only)
                os << UI::RESET;
        }
        os << " " << MENU_EXIT << ". Exit System\n";
    }

    // Выкананне дзеяння пункта з нумарам choice (1..count) над кантэкстам.
    void run(int choice, bool admin, Context& ctx) const
    {
        int number = 0;
        for (const auto& item : items_)
        {
            if (!visible(item, admin))
                continue;
            if (++number == choice)
            {
                item.action(ctx);
                return;
            }
        }
    }
};
