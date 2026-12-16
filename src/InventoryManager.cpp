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
std::vector<std::string> split(const std::string& line, char sep)
{
    std::vector<std::string> parts;
    std::string part;
    std::istringstream ss(line);
    while (std::getline(ss, part, sep))     // Разбіццё радка па зададзеным раздзяляльніку.
        parts.push_back(trim(part));        // Ачыстка прабелаў па краях кожнага фрагмента.
    return parts;
}

std::string lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });     // Прывядзенне сімвалаў да ніжняга рэгістра.
    return s;
}

MetricRecord make_metric_record(const Component& item)
{
    if (const auto* m = dynamic_cast<const Mouse*>(&item))                                  // Метрыка дрэва для мышэй — разрозненне DPI.
        return {static_cast<double>(m->dpi()), std::to_string(m->dpi()) + " DPI", item.article(), &item};
    if (const auto* mon = dynamic_cast<const Monitor*>(&item))                              // Метрыка дрэва для манітораў — частата абнаўлення.
        return {static_cast<double>(mon->refresh_rate()), std::to_string(mon->refresh_rate()) + " Hz", item.article(), &item};
    if (const auto* cpu = dynamic_cast<const Processor*>(&item))                            // Метрыка дрэва для працэсараў — тактавая частата.
        return {static_cast<double>(cpu->clock_mhz()), std::to_string(cpu->clock_mhz()) + " MHz", item.article(), &item};
    if (const auto* ram = dynamic_cast<const RAM*>(&item))                                  // Метрыка дрэва для АЗП — аб'ём памяці.
        return {static_cast<double>(ram->capacity_gb()), std::to_string(ram->capacity_gb()) + " GB", item.article(), &item};
    return {item.price(), "$" + format_double(item.price(), 2), item.article(), &item};     // Запасная метрыка па цане для астатніх катэгорый.
}
}

InventoryManager::InventoryManager(std::string data_dir) : dir_(std::move(data_dir)) {}     // Захаванне шляху да каталога файлаў даных.

std::string InventoryManager::path(const std::string& file) const
{
    return dir_.empty() ? file : dir_ + "/" + file;     // Складанне шляху да файла адносна каталога даных.
}

void InventoryManager::rebuild_tree()
{
    sku_tree_.clear();                                                      // Ачыстка глабальнага дрэва артыкулаў перад перабудовай.
    category_trees_.clear();                                                // Ачыстка дрэў катэгорый перад перабудовай.
    for (size_t i = 0; i < items_.size(); ++i)
    {
        const Component* ptr = items_[i].get();
        sku_tree_.add(SkuRecord{ptr->article(), ptr});                      // Даданне тавару ў індэкс па артыкуле.
        category_trees_[ptr->category_id()].add(make_metric_record(*ptr));  // Даданне тавару ў дрэва яго катэгорыі.
    }
}

bool InventoryManager::has_article(const std::string& article) const
{
    return sku_tree_.find(SkuRecord{article, nullptr}) != nullptr;  // Пошук артыкула ў індэксным дрэве.
}

size_t InventoryManager::index_of(const std::string& article) const
{
    for (size_t i = 0; i < items_.size(); ++i)
        if (items_[i]->article() == article)                                    // Параўнанне артыкула бягучай пазіцыі.
            return i;
    throw NotFoundException("Item with SKU [" + article + "] was not found.");  // Памылка пры адсутнасці артыкула ў кантэйнеры.
}

void InventoryManager::push_done(std::unique_ptr<Command> cmd)
{
    Logger::log(cmd->description());                    // Запіс апісання выкананай каманды ў журнал.
    history_.push(std::move(cmd));                      // Даданне каманды ў стэк гісторыі для адмены.
    redo_ = std::stack<std::unique_ptr<Command>>();     // Скід стэка паўтору пасля новага дзеяння.
    modified_ = true;
    clear_selection();                                  // Скід выбаркі, бо ўказальнікі могуць стаць несапраўднымі.
    rebuild_tree();                                     // Абнаўленне пошукавых дрэў пасля змянення каталога.
}

size_t InventoryManager::load_all()
{
    std::ifstream cat(path("categories.txt"));  // Адкрыццё маніфеста катэгорый.
    if (!cat)
        throw FileException("Failed to open category manifest: " + path("categories.txt"));

    items_ = Items();   // Ачыстка бягучага сховішча і стану перад загрузкай.
    clear_selection();
    categories_.clear();
    sku_tree_.clear();
    category_trees_.clear();
    history_ = std::stack<std::unique_ptr<Command>>();
    redo_ = std::stack<std::unique_ptr<Command>>();
    size_t bad = 0;

    std::string cat_line;
    while (std::getline(cat, cat_line))                             // Чытанне маніфеста катэгорый па радках.
    {
        if (trim(cat_line).empty() || trim(cat_line)[0] == '#')     // Пропуск пустых радкоў і каментарыяў.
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
            ComponentFactory::create(info.id);                      // Праверка падтрымкі катэгорыі фабрыкай.
            categories_[info.id] = info;
        }
        catch (const InventoryException& e)
        {
            ++bad;                                                  // Улік пашкоджанага радка маніфеста.
            std::cerr << "categories.txt error: " << e.what() << '\n';
        }
    }

    for (const auto& [id, info] : categories_)  // Загрузка файлаў даных па кожнай катэгорыі.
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
            if (trim(rec_line).empty() || trim(rec_line)[0] == '#')
                continue;
            try
            {
                auto item = ComponentFactory::create(id);   // Стварэнне аб'екта патрэбнага падкласа.
                std::istringstream ss(rec_line);
                item->deserialize(ss);                      // Дэсерыялізацыя палёў тавару з радка.
                if (ss.peek() != std::char_traits<char>::eof())
                    throw FileException("Extraneous tokens at end of record");
                if (has_article(item->article()))           // Праверка ўнікальнасці артыкула.
                    throw ValidationException("Duplicate SKU: " + item->article());

                sku_tree_.add(SkuRecord{item->article(), item.get()});
                items_.push_back(std::move(item));
            }
            catch (const InventoryException& e)
            {
                ++bad;  // Улік пашкоджанага запісу тавару.
                std::cerr << info.file << ':' << line_no << ": " << e.what() << '\n';
            }
        }
    }

    rebuild_tree();     // Пабудова індэксных дрэў пасля поўнай загрузкі.
    modified_ = false;
    Logger::log("Catalog database loaded successfully.");
    return bad;
}

void InventoryManager::save_all()
{
    for (const auto& [id, info] : categories_)  // Запіс кожнай катэгорыі ў яе асобны файл.
    {
        std::ofstream out(path(info.file), std::ios::trunc);
        if (!out)
            throw FileException("Unable to write file: " + path(info.file));

        std::vector<std::vector<std::string>> rows;
        std::vector<std::string> head = {"# ID", "SKU", "Name", "Manufacturer", "Price", "Qty"};    // Фарміраванне загалоўка табліцы.
        auto names = ComponentFactory::create(id)->field_names();
        for (size_t i = 4; i < names.size(); ++i)
            head.push_back(names[i]);
        rows.push_back(head);
        for (const auto& item : items_)                                                             // Серыялізацыя ўсіх тавараў бягучай катэгорыі.
        {
            if (item->category_id() != id)
                continue;
            std::ostringstream ss;
            item->serialize(ss);
            rows.push_back(split(ss.str(), ';'));
        }

        std::vector<size_t> width(head.size(), 0);  // Падлік шырыні слупкоў для выраўноўвання.
        for (const auto& r : rows)
            for (size_t c = 0; c < r.size() && c < width.size(); ++c)
                width[c] = std::max(width[c], utf8_length(r[c]));

        for (size_t n = 0; n < rows.size(); ++n)    // Вывад выраўнаваных радкоў у файл.
        {
            const auto& r = rows[n];
            for (size_t c = 0; c < r.size(); ++c)
            {
                out << r[c];
                if (c + 1 < r.size())
                    out << std::string(width[c] - utf8_length(r[c]), ' ') << " ; ";
            }
            out << '\n';
            if (n == 0)                             // Запіс раздзяляльнай лініі пасля загалоўка.
            {
                size_t total = 0;
                for (size_t w : width) total += w + 3;
                out << '#' << std::string(total - 4, '-') << '\n';
            }
        }
    }
    modified_ = false;                              // Скід прыкметы незахаваных змен.
    Logger::log("Database successfully persisted to storage.");
}

int InventoryManager::next_id(int category_id) const
{
    int max_id = category_id * 100;                 // Пачатковае базавае значэнне ID для катэгорыі.
    for (const auto& item : items_)
        if (item->category_id() == category_id)
            max_id = std::max(max_id, item->id());  // Пошук максімальнага занятага ID.
    return max_id + 1;
}

void InventoryManager::add(std::unique_ptr<Component> item)
{
    if (!item)                                      // Праверка ненулявога ўказальніка на тавар.
        throw ValidationException("Null item pointer provided.");
    if (!categories_.count(item->category_id()))    // Праверка наяўнасці катэгорыі ў каталогу.
        throw NotFoundException("Category has not been loaded.");
    if (has_article(item->article()))               // Праверка ўнікальнасці артыкула.
        throw ValidationException("SKU [" + item->article() + "] already exists.");

    auto cmd = std::make_unique<AddCommand>(items_, std::move(item));   // Стварэнне каманды дадання.
    cmd->execute();
    push_done(std::move(cmd));
}

void InventoryManager::remove(const std::string& article)
{
    auto cmd = std::make_unique<RemoveCommand>(items_, index_of(article));  // Стварэнне каманды выдалення па індэксе.
    cmd->execute();
    push_done(std::move(cmd));
}

void InventoryManager::edit(const std::string& article, int field_no, const std::string& value)
{
    auto cmd = std::make_unique<EditCommand>(items_, index_of(article), field_no, value);   // Стварэнне каманды рэдагавання поля.
    cmd->execute();
    push_done(std::move(cmd));
}

void InventoryManager::undo()
{
    if (history_.empty())           // Праверка наяўнасці каманд для адмены.
        throw InventoryException("Action history is empty. Nothing to undo.");
    auto cmd = std::move(history_.top());
    history_.pop();
    cmd->undo();                    // Адкат апошняй выкананай каманды.
    clear_selection();
    rebuild_tree();
    modified_ = true;
    Logger::log("Reverted: " + cmd->description());
    redo_.push(std::move(cmd));     // Перанос адмененай каманды ў стэк паўтору.
}

void InventoryManager::redo()
{
    if (redo_.empty())              // Праверка наяўнасці каманд для паўтору.
        throw InventoryException("Redo history is empty. Nothing to redo.");
    auto cmd = std::move(redo_.top());
    redo_.pop();
    cmd->execute();                 // Паўторнае выкананне адмененай каманды.
    clear_selection();
    rebuild_tree();
    modified_ = true;
    Logger::log("Redone: " + cmd->description());
    history_.push(std::move(cmd));  // Вяртанне каманды ў стэк гісторыі.
}

const Component& InventoryManager::find_by_article(const std::string& article) const
{
    const Component* found = find_by_article_bst(article);  // Пошук тавару праз індэкснае дрэва.
    if (!found)
        throw NotFoundException("Product with SKU [" + article + "] was not found.");
    return *found;
}

const Component* InventoryManager::find_by_article_bst(const std::string& article) const
{
    const SkuRecord* rec = sku_tree_.find(SkuRecord{article, nullptr});     // Зварот да бінарнага дрэва артыкулаў.
    return rec ? rec->component : nullptr;
}

void InventoryManager::display_sku_tree(std::ostream& os) const
{
    os << UI::CYAN << "--- Visual Binary Search Tree (Global SKU Index) ---\n" << UI::RESET;
    sku_tree_.print(os);    // Друкаванне структуры глабальнага дрэва артыкулаў.
    os << UI::GRAY << "Tree Node Count: " << sku_tree_.size() << UI::RESET << "\n";
}

std::string InventoryManager::category_tree_metric_name(int category_id)
{
    switch (category_id)    // Вызначэнне назвы ключавой метрыкі па катэгорыі.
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
    auto cat_it = categories_.find(category_id);    // Пошук метаданых абранай катэгорыі.
    if (cat_it == categories_.end())
        throw NotFoundException("Category does not exist.");

    os << UI::CYAN << "--- Visual Binary Search Tree: " << cat_it->second.name
       << " (sorted by " << category_tree_metric_name(category_id) << ") ---\n" << UI::RESET;
    auto tree_it = category_trees_.find(category_id);
    if (tree_it == category_trees_.end() || tree_it->second.isEmpty())  // Апрацоўка пустога дрэва катэгорыі.
    {
        os << "(Empty Tree)\n";
        os << UI::GRAY << "Tree Node Count: 0" << UI::RESET << "\n";
        return;
    }
    tree_it->second.print(os);                                          // Друкаванне дрэва катэгорыі і колькасці вузлоў.
    os << UI::GRAY << "Tree Node Count: " << tree_it->second.size() << UI::RESET << "\n";
}

std::vector<const Component*> InventoryManager::all() const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)     // Збор невалодаючых указальнікаў на ўсе тавары.
        result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::filter_by_category(int category_id) const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->category_id() == category_id)     // Адбор тавараў абранай катэгорыі.
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::filter_by_department(Department dept) const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->department() == dept)     // Адбор тавараў зададзенага аддзела.
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::filter_low_stock(int threshold) const
{
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->quantity() <= threshold)  // Адбор пазіцый з рэшткам не вышэй за парог.
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::filter_by_attributes(const FilterCriteria& f) const
{
    auto check_bounds = [](auto lo, auto hi, const char* label)     // Праверка карэктнасці лікавых межаў фільтра.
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

    std::string sku_needle    = lower(f.article);   // Падрыхтоўка тэкставых шаблонаў у ніжнім рэгістры.
    std::string name_needle   = lower(f.name);
    std::string brand_needle  = lower(f.manufacturer);
    std::string conn_needle   = lower(f.connection);
    std::string switch_needle = lower(f.switch_type);
    std::vector<const Component*> result;

    for (const auto& item : items_)
    {
        if (!f.category_ids.empty() &&          // Фільтрацыя па спісе дазволеных катэгорый.
            std::find(f.category_ids.begin(), f.category_ids.end(), item->category_id()) == f.category_ids.end())
            continue;
        if (f.id >= 0 && item->id() != f.id)    // Праверка агульных атрыбутаў базавага класа.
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

        if (!conn_needle.empty())                           // Праверка інтэрфейсу падключэння для перыферыі.
        {
            const auto* p = dynamic_cast<const PeripheralDevice*>(item.get());
            if (!p || lower(p->connection()).find(conn_needle) == std::string::npos)
                continue;
        }
        if (f.min_dpi >= 0 || f.max_dpi >= 0)               // Праверка дыяпазону DPI для мышэй.
        {
            const auto* m = dynamic_cast<const Mouse*>(item.get());
            if (!m || (f.min_dpi >= 0 && m->dpi() < f.min_dpi) || (f.max_dpi >= 0 && m->dpi() > f.max_dpi))
                continue;
        }
        if (!switch_needle.empty())                         // Праверка тыпу пераключальнікаў для клавіятур.
        {
            const auto* k = dynamic_cast<const Keyboard*>(item.get());
            if (!k || lower(k->switch_type()).find(switch_needle) == std::string::npos)
                continue;
        }
        if (f.min_refresh >= 0 || f.max_refresh >= 0)       // Праверка частаты абнаўлення для манітораў.
        {
            const auto* mon = dynamic_cast<const Monitor*>(item.get());
            if (!mon || (f.min_refresh >= 0 && mon->refresh_rate() < f.min_refresh) ||
                (f.max_refresh >= 0 && mon->refresh_rate() > f.max_refresh))
                continue;
        }
        if (f.min_tdp >= 0 || f.max_tdp >= 0)               // Праверка TDP для ўнутраных камплектуючых.
        {
            const auto* h = dynamic_cast<const InternalHardware*>(item.get());
            if (!h || (f.min_tdp >= 0 && h->tdp() < f.min_tdp) || (f.max_tdp >= 0 && h->tdp() > f.max_tdp))
                continue;
        }
        if (f.min_clock >= 0 || f.max_clock >= 0)           // Праверка тактавай частаты для працэсараў.
        {
            const auto* cpu = dynamic_cast<const Processor*>(item.get());
            if (!cpu || (f.min_clock >= 0 && cpu->clock_mhz() < f.min_clock) ||
                (f.max_clock >= 0 && cpu->clock_mhz() > f.max_clock))
                continue;
        }
        if (f.min_capacity >= 0 || f.max_capacity >= 0)     // Праверка аб'ёму памяці для АЗП.
        {
            const auto* ram = dynamic_cast<const RAM*>(item.get());
            if (!ram || (f.min_capacity >= 0 && ram->capacity_gb() < f.min_capacity) ||
                (f.max_capacity >= 0 && ram->capacity_gb() > f.max_capacity))
                continue;
        }
        result.push_back(item.get());                       // Даданне тавару, які прайшоў усе крытэрыі.
    }
    return result;
}

std::vector<const Component*> InventoryManager::search_by_manufacturer(const std::string& text) const
{
    std::string needle = lower(text);
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (lower(item->manufacturer()).find(needle) != std::string::npos)  // Рэгістранезалежны пошук па вытворцы.
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::search_by_name(const std::string& text) const
{
    std::string needle = lower(text);
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (lower(item->name()).find(needle) != std::string::npos)  // Рэгістранезалежны пошук па назве.
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::search_by_price(double lo, double hi) const
{
    if (lo > hi)                                            // Праверка карэктнасці межаў дыяпазону цэн.
        throw ValidationException("Lower price bound cannot exceed upper bound.");
    std::vector<const Component*> result;
    for (const auto& item : items_)
        if (item->price() >= lo && item->price() <= hi)     // Адбор тавараў у зададзеным дыяпазоне цэн.
            result.push_back(item.get());
    return result;
}

std::vector<const Component*> InventoryManager::sort_list(std::vector<const Component*> view, SortKey key, bool own_algorithm, bool ascending)
{
    auto less = [key, ascending](const Component* a, const Component* b)    // Кампаратар па ключы і напрамку сартавання.
    {
        const Component* lhs = ascending ? a : b;                           // Выбар левага аперанда з улікам парадку.
        const Component* rhs = ascending ? b : a;                           // Выбар правага аперанда з улікам парадку.
        switch (key)
        {
        case SortKey::Price:      return lhs->price() < rhs->price();
        case SortKey::Name:       return lhs->name() < rhs->name();
        case SortKey::TotalValue: return lhs->total() < rhs->total();
        case SortKey::Quantity:
        default:                  return lhs->quantity() < rhs->quantity();
        }
    };

    if (own_algorithm)  // Выбар уласнага або стандартнага алгарытму сартавання.
        sort_own(view.begin(), view.end(), less);
    else
        std::sort(view.begin(), view.end(), less);
    return view;
}

std::vector<const Component*> InventoryManager::sorted(SortKey key, bool own_algorithm, bool ascending) const
{
    return sort_list(all(), key, own_algorithm, ascending);     // Сартаванне поўнага спіса тавараў каталога.
}

void InventoryManager::set_selection(std::vector<const Component*> list)
{
    selection_ = std::move(list);   // Захаванне спіса як актыўнай выбаркі.
    has_selection_ = true;
}

void InventoryManager::clear_selection()
{
    selection_.clear();     // Ачыстка выбаркі і скід сцяга актыўнасці.
    has_selection_ = false;
}

void InventoryManager::refine_selection(const FilterCriteria& criteria)
{
    if (!has_selection_)                            // Праверка наяўнасці актыўнай выбаркі.
        throw InventoryException("No active selection.");
    auto matched = filter_by_attributes(criteria);  // Атрыманне пазіцый, якія адпавядаюць фільтру.
    std::vector<const Component*> result;
    for (const Component* c : selection_)           // Перасячэнне з бягучай выбаркай з захаваннем парадку.
        if (std::find(matched.begin(), matched.end(), c) != matched.end())
            result.push_back(c);
    selection_ = std::move(result);
}

void InventoryManager::sort_selection(SortKey key, bool own_algorithm, bool ascending)
{
    if (!has_selection_)                                                // Праверка наяўнасці актыўнай выбаркі.
        throw InventoryException("No active selection.");
    selection_ = sort_list(selection_, key, own_algorithm, ascending);  // Сартаванне элементаў бягучай выбаркі.
}

void InventoryManager::write_report(const std::string& file) const
{
    write_report(file, all());  // Фарміраванне справаздачы па ўсім каталогу.
}

void InventoryManager::write_report(const std::string& file, const std::vector<const Component*>& list) const
{
    std::ofstream out(path(file), std::ios::trunc);     // Адкрыццё файла справаздачы з перазапісам.
    if (!out)
        throw FileException("Unable to generate report: " + path(file));

    const std::string rule = "+------+------------+------------+----------------------------------+----------------------+------------+--------+--------------+\n";     // Гарызантальная рамка табліцы.
    out << rule                                                                                                                                                         // Запіс загалоўка табліцы справаздачы.
        << "| " << std::left << std::setw(4) << "No"
        << " | " << std::setw(10) << "SKU"
        << " | " << std::setw(10) << "Category"
        << " | " << std::setw(32) << "Product Name"
        << " | " << std::setw(20) << "Manufacturer"
        << " | " << std::right << std::setw(10) << "Price ($)"
        << " | " << std::setw(6) << "Qty"
        << " | " << std::setw(12) << "Total ($)" << " |\n"
        << rule;

    int n = 1;
    for (const Component* item : list)  // Паслядоўны запіс радкоў па ўсіх таварах спіса.
    {
        out << "| " << std::left << std::setw(4) << n++
            << " | " << std::setw(10) << item->article()
            << " | " << std::setw(10) << item->category_name()
            << " | " << std::setw(32) << item->name()
            << " | " << std::setw(20) << item->manufacturer()
            << " | " << std::right << std::setw(10) << format_double(item->price(), 2)
            << " | " << std::setw(6) << item->quantity()
            << " | " << std::setw(12) << format_double(item->total(), 2) << " |\n";
    }
    out << rule;

    double sum = std::accumulate(list.begin(), list.end(), 0.0,     // Падлік агульнага кошту пазіцый у справаздачы.
                                 [](double s, const Component* p) { return s + p->total(); });

    out << "Total Inventory Units: " << list.size() << " items | Gross Valuation: $" << format_double(sum, 2) << '\n';  // Запіс выніковага радка справаздачы.

    Logger::log("Exported formal inventory report: " + file);
}

void print_table(std::ostream& os, const std::vector<const Component*>& list)
{
    if (list.empty())   // Апрацоўка пустога выніку выбаркі.
    {
        os << UI::YELLOW << "No matching records found.\n" << UI::RESET;
        return;
    }

    std::map<int, std::vector<const Component*>> groups;    // Групоўка пазіцый па ідэнтыфікатары катэгорыі.
    for (const Component* c : list)
        groups[c->category_id()].push_back(c);

    for (const auto& [id, group] : groups)              // Вывад асобнай табліцы для кожнай катэгорыі.
    {
        os << UI::CYAN << UI::BOLD << "\n=== " << group.front()->category_name()
           << " Section (" << group.size() << " items) ===\n" << UI::RESET;
        os << UI::BLUE;
        group.front()->print_header(os);                // Паліморфны вывад загалоўка слупкоў катэгорыі.
        os << UI::RESET << '\n';
        os << std::string(85, '-') << '\n';
        for (const Component* c : group)
        {
            if (c->quantity() <= LOW_STOCK_THRESHOLD)   // Падсветка чырвоным пры нізкім рэштку.
                os << UI::RED;
            c->print_row(os);                           // Паліморфны вывад радка даных тавару.
            os << UI::RESET << '\n';
        }
    }
}

void print_card(std::ostream& os, const Component& item)
{
    os << UI::CYAN << "┌──────────────────────────────────────────────┐\n";                 // Вывад верхняй рамкі і загалоўка карткі.
    os << "│ Product Details: " << std::left << std::setw(28) << item.name() << "│\n";
    os << "├──────────────────────────────────────────────┤\n" << UI::RESET;
    os << " SKU:          " << item.article() << "\n";                                      // Вывад асноўных характарыстык тавару.
    os << " Category:     " << item.category_name() << "\n";
    os << " Manufacturer: " << item.manufacturer() << "\n";
    os << " Unit Price:   $" << format_double(item.price(), 2) << "\n";
    os << " Stock Level:  " << item.quantity();
    if (item.quantity() <= LOW_STOCK_THRESHOLD)                                             // Папярэджанне аб крытычна нізкім рэштку.
        os << UI::RED << " [LOW STOCK!]" << UI::RESET;
    os << "\n Total Value:  $" << format_double(item.total(), 2) << "\n";
    os << UI::CYAN << "└──────────────────────────────────────────────┘\n" << UI::RESET;    // Закрыццё ніжняй рамкі карткі.
}
