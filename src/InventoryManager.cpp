#include "InventoryManager.h"
#include "Algorithms.h"
#include "ComponentFactory.h"
#include "Internals.h"
#include "Logger.h"
#include "Peripherals.h"
#include "constants.h"
#include "exceptions.h"
#include "validation.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>

namespace
{
// Разбіццё радка па зададзеным сімвале-раздзяляльніку з ачысткай прабелаў.
std::vector<std::string> split(const std::string& line, char sep)
{
    std::vector<std::string> parts;
    std::string part;
    std::istringstream ss(line);
    while (std::getline(ss, part, sep))
        parts.push_back(trim(part));
    return parts;
}

// Прывядзенне радка да ніжняга рэгістра для рэгістранезалежнага пошуку.
std::string lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}
// Фарміраванне індэкснага запісу для дрэва катэгорыі па яе ключавой характарыстыцы.
MetricRecord make_metric_record(const Component& item)
{
    if (const auto* m = dynamic_cast<const Mouse*>(&item))
        return {static_cast<double>(m->dpi()), std::to_string(m->dpi()) + " DPI", item.article(), &item};
    if (const auto* mon = dynamic_cast<const Monitor*>(&item))
        return {static_cast<double>(mon->refresh_rate()), std::to_string(mon->refresh_rate()) + " Hz", item.article(), &item};
    if (const auto* cpu = dynamic_cast<const Processor*>(&item))
        return {static_cast<double>(cpu->clock_mhz()), std::to_string(cpu->clock_mhz()) + " MHz", item.article(), &item};
    if (const auto* ram = dynamic_cast<const RAM*>(&item))
        return {static_cast<double>(ram->capacity_gb()), std::to_string(ram->capacity_gb()) + " GB", item.article(), &item};
    return {item.price(), "$" + format_double(item.price(), 2), item.article(), &item};
}
}

InventoryManager::InventoryManager(std::string data_dir) : dir_(std::move(data_dir)) {}

std::string InventoryManager::path(const std::string& file) const
{
    return dir_.empty() ? file : dir_ + "/" + file;
}

// Перабудова бінарных дрэў пошуку пасля змянення складу каталога.
void InventoryManager::rebuild_tree()
{
    sku_tree_.clear();
    category_trees_.clear();
    for (size_t i = 0; i < items_.size(); ++i)
    {
        const Component* ptr = items_[i].get();
        sku_tree_.add(SkuRecord{ptr->article(), ptr});
        category_trees_[ptr->category_id()].add(make_metric_record(*ptr));
    }
}

// Хуткая праверка наяўнасці артыкула праз індэкснае бінарнае дрэва.
bool InventoryManager::has_article(const std::string& article) const
{
    return sku_tree_.find(SkuRecord{article, nullptr}) != nullptr;
}

// Пошук парадкавага індэкса тавару ў кантэйнеры па яго артыкуле.
size_t InventoryManager::index_of(const std::string& article) const
{
    for (size_t i = 0; i < items_.size(); ++i)
        if (items_[i]->article() == article)
            return i;
    throw NotFoundException("Item with SKU [" + article + "] was not found.");
}

// Захаванне выкананай каманды ў стэку гісторыі і абнаўленне індэкса.
void InventoryManager::push_done(std::unique_ptr<Command> cmd)
{
    Logger::log(cmd->description());
    history_.push(std::move(cmd));
    redo_ = std::stack<std::unique_ptr<Command>>(); // Новае дзеянне робіць адмененыя непрыдатнымі.
    modified_ = true;
    rebuild_tree();
}

// Двухэтапная загрузка спіса катэгорый і ўсіх звязаных файлаў тавараў.
size_t InventoryManager::load_all()
{
    std::ifstream cat(path("categories.txt"));
    if (!cat)
        throw FileException("Failed to open category manifest: " + path("categories.txt"));

    items_ = Items();
    categories_.clear();
    sku_tree_.clear();
    category_trees_.clear();
    history_ = std::stack<std::unique_ptr<Command>>();
    redo_ = std::stack<std::unique_ptr<Command>>();
    size_t bad = 0;

    // Чытанне маніфеста катэгорый з пропускам пашкоджаных радкоў.
    std::string cat_line;
    while (std::getline(cat, cat_line))
    {
        if (trim(cat_line).empty())
            continue;
        auto parts = split(cat_line, ';');
        try
        {
            if (parts.size() < 3)
                throw FileException("Malformed line in categories.txt");
            CategoryInfo info;
            info.id = parse_int(parts[0], "Category ID");
            info.name = parts[1];
            info.file = parts[2];
            ComponentFactory::create(info.id);
            categories_[info.id] = info;
        }
        catch (const InventoryException& e)
        {
            ++bad;
            std::cerr << "categories.txt error: " << e.what() << '\n';
        }
    }

    // Загрузка і праверка запісаў з кожнага файла катэгорыі.
    for (const auto& [id, info] : categories_)
    {
        std::ifstream in(path(info.file));
        if (!in)
        {
            Logger::log("Data file not found for: " + info.file);
            continue;
        }

        int line_no = 0;
        std::string rec_line;
        while (std::getline(in, rec_line))
        {
            ++line_no;
            if (trim(rec_line).empty())
                continue;
            try
            {
                auto item = ComponentFactory::create(id);
                std::istringstream ss(rec_line);
                item->deserialize(ss);
                if (ss.peek() != std::char_traits<char>::eof())
                    throw FileException("Extraneous tokens at end of record");
                if (has_article(item->article()))
                    throw ValidationException("Duplicate SKU: " + item->article());

                sku_tree_.add(SkuRecord{item->article(), item.get()});
                items_.push_back(std::move(item));
            }
            catch (const InventoryException& e)
            {
                ++bad;
                std::cerr << info.file << ':' << line_no << ": " << e.what() << '\n';
            }
        }
    }

    rebuild_tree();
    modified_ = false;
    Logger::log("Catalog database loaded successfully.");
    return bad;
}

// Запіс бягучага стану каталога па адпаведных файлах катэгорый.
void InventoryManager::save_all()
{
    for (const auto& [id, info] : categories_)
    {
        std::ofstream out(path(info.file), std::ios::trunc);
        if (!out)
            throw FileException("Unable to write file: " + path(info.file));
        for (const auto& item : items_)
        {
            if (item->category_id() != id)
                continue;
            item->serialize(out);
            out << '\n';
        }
    }
    modified_ = false;
    Logger::log("Database successfully persisted to storage.");
}

// Вылічэнне наступнага свабоднага ідэнтыфікатара ў межах абранай катэгорыі.
int InventoryManager::next_id(int category_id) const
{
    int max_id = category_id * 100;
    for (const auto& item : items_)
        if (item->category_id() == category_id)
            max_id = std::max(max_id, item->id());
    return max_id + 1;
}

// Даданне новай пазіцыі з праверкай унікальнасці артыкула праз шаблон «Каманда».
void InventoryManager::add(std::unique_ptr<Component> item)
{
    if (!item)
        throw ValidationException("Null item pointer provided.");
    if (!categories_.count(item->category_id()))
        throw NotFoundException("Category has not been loaded.");
    if (has_article(item->article()))
        throw ValidationException("SKU [" + item->article() + "] already exists.");

    auto cmd = std::make_unique<AddCommand>(items_, std::move(item));
    cmd->execute();
    push_done(std::move(cmd));
}

void InventoryManager::remove(const std::string& article)
{
    auto cmd = std::make_unique<RemoveCommand>(items_, index_of(article));
    cmd->execute();
    push_done(std::move(cmd));
}

void InventoryManager::edit(const std::string& article, int field_no, const std::string& value)
{
    auto cmd = std::make_unique<EditCommand>(items_, index_of(article), field_no, value);
    cmd->execute();
    push_done(std::move(cmd));
}

// Адмена апошняй выкананай аперацыі з вяршыні стэка гісторыі.
void InventoryManager::undo()
{
    if (history_.empty())
        throw InventoryException("Action history is empty. Nothing to undo.");
    auto cmd = std::move(history_.top());
    history_.pop();
    cmd->undo();
    rebuild_tree();
    modified_ = true;
    Logger::log("Reverted: " + cmd->description());
    redo_.push(std::move(cmd));
}

// Паўторнае выкананне апошняй адмененай аперацыі з вяршыні стэка redo_.
void InventoryManager::redo()
{
    if (redo_.empty())
        throw InventoryException("Redo history is empty. Nothing to redo.");
    auto cmd = std::move(redo_.top());
    redo_.pop();
    cmd->execute();
    rebuild_tree();
    modified_ = true;
    Logger::log("Redone: " + cmd->description());
    history_.push(std::move(cmd));
}

const Component& InventoryManager::find_by_article(const std::string& article) const
{
    const Component* found = find_by_article_bst(article);
    if (!found)
        throw NotFoundException("Product with SKU [" + article + "] was not found.");
    return *found;
}

const Component* InventoryManager::find_by_article_bst(const std::string& article) const
{
    const SkuRecord* rec = sku_tree_.find(SkuRecord{article, nullptr});
    return rec ? rec->component : nullptr;
}

void InventoryManager::display_sku_tree(std::ostream& os) const
{
    os << UI::CYAN << "--- Visual Binary Search Tree (Global SKU Index) ---\n" << UI::RESET;
    sku_tree_.print(os);
    os << UI::GRAY << "Tree Node Count: " << sku_tree_.size() << UI::RESET << "\n";
}

std::string InventoryManager::category_tree_metric_name(int category_id)
{
    switch (category_id)
    {
    case CAT_MOUSE:     return "DPI";
    case CAT_KEYBOARD:  return "Price";
    case CAT_MONITOR:   return "Refresh Rate";
    case CAT_PROCESSOR: return "Clock Speed";
    case CAT_RAM:       return "Capacity";
    default:            return "Price";
    }
}

void InventoryManager::display_category_tree(int category_id, std::ostream& os) const
{
    auto cat_it = categories_.find(category_id);
    if (cat_it == categories_.end())
        throw NotFoundException("Category does not exist.");

    os << UI::CYAN << "--- Visual Binary Search Tree: " << cat_it->second.name
       << " (sorted by " << category_tree_metric_name(category_id) << ") ---\n" << UI::RESET;
    auto tree_it = category_trees_.find(category_id);
    if (tree_it == category_trees_.end() || tree_it->second.isEmpty())
    {
        os << "(Empty Tree)\n";
        os << UI::GRAY << "Tree Node Count: 0" << UI::RESET << "\n";
        return;
    }
    tree_it->second.print(os);
    os << UI::GRAY << "Tree Node Count: " << tree_it->second.size() << UI::RESET << "\n";
}

std::vector<const Component*> InventoryManager::all() const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)
        result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::filter_by_category(int category_id) const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->category_id() == category_id)
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::filter_by_department(Department dept) const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->department() == dept)
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::filter_low_stock(int threshold) const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->quantity() <= threshold)
            result.push_back(item.get());
    return result;
}

// Камбінаваная фільтрацыя каталога па любых атрыбутах тавару і яго падкласаў.
std::vector<const Component*> InventoryManager::filter_by_attributes(const FilterCriteria& f) const
{
    auto check_bounds = [](auto lo, auto hi, const char* label)
    {
        if (lo >= 0 && hi >= 0 && lo > hi)
            throw ValidationException(std::string("Minimum ") + label + " cannot exceed maximum " + label + ".");
    };

    check_bounds(f.min_price, f.max_price, "price");
    check_bounds(f.min_qty, f.max_qty, "stock quantity");
    check_bounds(f.min_dpi, f.max_dpi, "DPI");
    check_bounds(f.min_refresh, f.max_refresh, "refresh rate");
    check_bounds(f.min_tdp, f.max_tdp, "TDP");
    check_bounds(f.min_clock, f.max_clock, "clock speed");
    check_bounds(f.min_capacity, f.max_capacity, "RAM capacity");

    std::string sku_needle    = lower(f.article);
    std::string name_needle   = lower(f.name);
    std::string brand_needle  = lower(f.manufacturer);
    std::string conn_needle   = lower(f.connection);
    std::string switch_needle = lower(f.switch_type);
    std::vector<const Component*> result;

    for (const auto& item : items_)
    {
        if (!f.category_ids.empty() &&
            std::find(f.category_ids.begin(), f.category_ids.end(), item->category_id()) == f.category_ids.end())
            continue;
        if (f.id >= 0 && item->id() != f.id)
            continue;
        if (!sku_needle.empty() && lower(item->article()).find(sku_needle) == std::string::npos)
            continue;
        if (!name_needle.empty() && lower(item->name()).find(name_needle) == std::string::npos)
            continue;
        if (!brand_needle.empty() && lower(item->manufacturer()).find(brand_needle) == std::string::npos)
            continue;
        if (f.min_price >= 0.0 && item->price() < f.min_price)
            continue;
        if (f.max_price >= 0.0 && item->price() > f.max_price)
            continue;
        if (f.min_qty >= 0 && item->quantity() < f.min_qty)
            continue;
        if (f.max_qty >= 0 && item->quantity() > f.max_qty)
            continue;

        if (!conn_needle.empty())
        {
            const auto* p = dynamic_cast<const PeripheralDevice*>(item.get());
            if (!p || lower(p->connection()).find(conn_needle) == std::string::npos)
                continue;
        }
        if (f.min_dpi >= 0 || f.max_dpi >= 0)
        {
            const auto* m = dynamic_cast<const Mouse*>(item.get());
            if (!m || (f.min_dpi >= 0 && m->dpi() < f.min_dpi) || (f.max_dpi >= 0 && m->dpi() > f.max_dpi))
                continue;
        }
        if (!switch_needle.empty())
        {
            const auto* k = dynamic_cast<const Keyboard*>(item.get());
            if (!k || lower(k->switch_type()).find(switch_needle) == std::string::npos)
                continue;
        }
        if (f.min_refresh >= 0 || f.max_refresh >= 0)
        {
            const auto* mon = dynamic_cast<const Monitor*>(item.get());
            if (!mon || (f.min_refresh >= 0 && mon->refresh_rate() < f.min_refresh) ||
                (f.max_refresh >= 0 && mon->refresh_rate() > f.max_refresh))
                continue;
        }
        if (f.min_tdp >= 0 || f.max_tdp >= 0)
        {
            const auto* h = dynamic_cast<const InternalHardware*>(item.get());
            if (!h || (f.min_tdp >= 0 && h->tdp() < f.min_tdp) || (f.max_tdp >= 0 && h->tdp() > f.max_tdp))
                continue;
        }
        if (f.min_clock >= 0 || f.max_clock >= 0)
        {
            const auto* cpu = dynamic_cast<const Processor*>(item.get());
            if (!cpu || (f.min_clock >= 0 && cpu->clock_mhz() < f.min_clock) ||
                (f.max_clock >= 0 && cpu->clock_mhz() > f.max_clock))
                continue;
        }
        if (f.min_capacity >= 0 || f.max_capacity >= 0)
        {
            const auto* ram = dynamic_cast<const RAM*>(item.get());
            if (!ram || (f.min_capacity >= 0 && ram->capacity_gb() < f.min_capacity) ||
                (f.max_capacity >= 0 && ram->capacity_gb() > f.max_capacity))
                continue;
        }
        result.push_back(item.get());
    }
    return result;
}

std::vector<const Component*> InventoryManager::search_by_manufacturer(const std::string& text) const
{
    std::string needle = lower(text);
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (lower(item->manufacturer()).find(needle) != std::string::npos)
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::search_by_name(const std::string& text) const
{
    std::string needle = lower(text);
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (lower(item->name()).find(needle) != std::string::npos)
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::search_by_price(double lo, double hi) const
{
    if (lo > hi)
        throw ValidationException("Lower price bound cannot exceed upper bound.");
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->price() >= lo && item->price() <= hi)
            result.push_back(item.get());
    return result;
}

// Сартаванне выбаркі каталога ўласным метадам выбару або стандартным алгарытмам.
std::vector<const Component*> InventoryManager::sorted(SortKey key, bool own_algorithm) const
{
    auto view = all();
    auto less = [key](const Component* a, const Component* b)
    {
        switch (key)
        {
        case SortKey::Price:      return a->price() < b->price();
        case SortKey::Name:       return a->name() < b->name();
        case SortKey::TotalValue: return a->total() < b->total();
        case SortKey::Quantity:
        default:                  return a->quantity() < b->quantity();
        }
    };

    if (own_algorithm)
        sort_own(view.begin(), view.end(), less);
    else
        std::sort(view.begin(), view.end(), less);
    return view;
}

// Фарміраванне выніковай тэкставай справаздачы з падлікам агульнага кошту склада.
void InventoryManager::write_report(const std::string& file) const
{
    std::ofstream out(path(file), std::ios::trunc);
    if (!out)
        throw FileException("Unable to generate report: " + path(file));

    out << "==========================================================================================\n";
    out << "                             HARDWARE INVENTORY AUDIT REPORT                              \n";
    out << "==========================================================================================\n";
    out << std::left << std::setw(5)  << "No"
        << std::setw(12) << "SKU"
        << std::setw(30) << "Product Name"
        << std::setw(18) << "Manufacturer"
        << std::right 
        << std::setw(8)  << "Qty" 
        << std::setw(14) << "Total Val ($)" << '\n';
    out << "------------------------------------------------------------------------------------------\n";

    int n = 1;
    for (const auto& item : items_)
    {
        out << std::left << std::setw(5)  << n++
            << std::setw(12) << item->article()
            << std::setw(30) << item->name()
            << std::setw(18) << item->manufacturer()
            << std::right 
            << std::setw(8)  << item->quantity()
            << std::setw(14) << format_double(item->total(), 2) << '\n';
    }

    double sum = std::accumulate(items_.data(), items_.data() + items_.size(), 0.0,
                                 [](double s, const std::unique_ptr<Component>& p) { return s + p->total(); });

    out << "==========================================================================================\n";
    out << "Total Inventory Units: " << items_.size() << " items | Gross Valuation: $" << format_double(sum, 2) << '\n';

    Logger::log("Exported formal inventory report: " + file);
}

// Групоўка пазіцый па катэгорыях і паліморфны таблічны вывад у паток.
void print_table(std::ostream& os, const std::vector<const Component*>& list)
{
    if (list.empty())
    {
        os << UI::YELLOW << "No matching records found.\n" << UI::RESET;
        return;
    }

    std::map<int, std::vector<const Component*>> groups;
    for (const Component* c : list)
        groups[c->category_id()].push_back(c);

    for (const auto& [id, group] : groups)
    {
        os << UI::CYAN << UI::BOLD << "\n=== " << group.front()->category_name()
           << " Section (" << group.size() << " items) ===\n" << UI::RESET;
        os << UI::BLUE;
        group.front()->print_header(os);
        os << UI::RESET << '\n';
        os << std::string(85, '-') << '\n';
        for (const Component* c : group)
        {
            if (c->quantity() <= LOW_STOCK_THRESHOLD)
                os << UI::RED;
            c->print_row(os);
            os << UI::RESET << '\n';
        }
    }
}

// Вывад падрабязнай карткі асобнага тавару ў рамцы.
void print_card(std::ostream& os, const Component& item)
{
    os << UI::CYAN << "┌──────────────────────────────────────────────┐\n";
    os << "│ Product Details: " << std::left << std::setw(28) << item.name() << "│\n";
    os << "├──────────────────────────────────────────────┤\n" << UI::RESET;
    os << " SKU:          " << item.article() << "\n";
    os << " Category:     " << item.category_name() << "\n";
    os << " Manufacturer: " << item.manufacturer() << "\n";
    os << " Unit Price:   $" << format_double(item.price(), 2) << "\n";
    os << " Stock Level:  " << item.quantity();
    if (item.quantity() <= LOW_STOCK_THRESHOLD)
        os << UI::RED << " [LOW STOCK!]" << UI::RESET;
    os << "\n Total Value:  $" << format_double(item.total(), 2) << "\n";
    os << UI::CYAN << "└──────────────────────────────────────────────┘\n" << UI::RESET;
}
