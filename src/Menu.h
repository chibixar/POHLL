#pragma once
#include "constants.h"
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

template <typename Context>
class Menu                                          // Шаблонны клас кансольнага меню для кантэксту Context.
{
public:
    using Action = std::function<void(Context&)>;   // Тып функцыі-апрацоўшчыка пункта меню.

private:
    struct Item             // Пункт меню з надпісам, дзеяннем і правам доступу.
    {
        std::string title;  // Тэкст пункта ў спісе меню.
        Action action;      // Дзеянне, выканальнае пры выбары пункта.
        bool admin_only;    // Прыкмета даступнасці толькі адміністратару.
    };

    std::string title_;         // Загаловак меню.
    std::vector<Item> items_;   // Пункты ў парадку дадання.

    bool visible(const Item& item, bool admin) const { return admin || !item.admin_only; }  // Праверка бачнасці пункта для ролі.

public:
    explicit Menu(std::string title) : title_(std::move(title)) {}  // Ініцыялізацыя меню з зададзеным загалоўкам.

    void add(std::string title, Action action, bool admin_only = false)             // Даданне пункта ў канец спіса меню.
    {
        items_.push_back(Item{std::move(title), std::move(action), admin_only});    // Захаванне новага пункта меню.
    }

    size_t count(bool admin) const      // Падлік пунктаў, даступных для ролі.
    {
        size_t n = 0;
        for (const auto& item : items_)
            if (visible(item, admin))   // Улік толькі бачных пунктаў.
                ++n;
        return n;
    }

    void print(bool admin, std::ostream& os = std::cout) const                          // Вывад даступных пунктаў і пункта выхаду.
    {
        os << "\n" << UI::MAGENTA << UI::BOLD << title_ << UI::RESET << "\n";           // Друк загалоўка меню.
        size_t number = 0;
        for (const auto& item : items_)
        {
            if (!visible(item, admin))                                                  // Пропуск схаваных для ролі пунктаў.
                continue;
            ++number;
            if (item.admin_only)                                                        // Вылучэнне колерам адміністрацыйных пунктаў.
                os << UI::YELLOW;
            os << (number < 10 ? " " : "") << number << ". " << item.title << "\n";     // Вывад нумара і назвы пункта.
            if (item.admin_only)
                os << UI::RESET;
        }
        os << " " << MENU_EXIT << ". Exit System\n";                                    // Вывад пункта выхаду з праграмы.
    }

    void run(int choice, bool admin, Context& ctx) const    // Выкананне дзеяння выбранага пункта меню.
    {
        int number = 0;
        for (const auto& item : items_)
        {
            if (!visible(item, admin))                      // Пропуск недаступных для ролі пунктаў.
                continue;
            if (++number == choice)                         // Пошук пункта па бачным парадкавым нумары.
            {
                item.action(ctx);                           // Выклік апрацоўшчыка над кантэкстам.
                return;
            }
        }
    }
};
