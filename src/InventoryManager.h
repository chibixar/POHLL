#pragma once
#include "Command.h"
#include "Component.h"
#include "tree.h"
#include <map>
#include <memory>
#include <stack>
#include <string>
#include <vector>

// Крытэрыі сартавання пазіцый каталога.
enum class SortKey { Price = 1, Name = 2, Quantity = 3, TotalValue = 4 };

// Індэксны запіс для пошуку тавару па артыкуле ў бінарным дрэве.
struct SkuRecord
{
    std::string article;                // Унікальны артыкул як ключ параўнання.
    const Component* component = nullptr; // Невалодаючы ўказальнік на аб'ект тавару.

    bool operator<(const SkuRecord& o) const { return article < o.article; }
    bool operator==(const SkuRecord& o) const { return article == o.article; }
};

inline std::ostream& operator<<(std::ostream& os, const SkuRecord& r)
{
    os << "[" << r.article << "]";
    return os;
}

// Індэксны запіс для пабудовы бінарнага дрэва катэгорыі па ключавой лікавай характарыстыцы.
struct MetricRecord
{
    double metric = 0.0;                  // Значэнне ключавой характарыстыкі катэгорыі.
    std::string label;                    // Адфарматаваны подпіс значэння (напр. "20000 DPI").
    std::string article;                  // Артыкул для развязвання роўных значэнняў.
    const Component* component = nullptr; // Невалодаючы ўказальнік на тавар.

    bool operator<(const MetricRecord& o) const
    {
        return metric != o.metric ? metric < o.metric : article < o.article;
    }
    bool operator==(const MetricRecord& o) const
    {
        return metric == o.metric && article == o.article;
    }
};

inline std::ostream& operator<<(std::ostream& os, const MetricRecord& r)
{
    os << "[" << r.label << " | " << r.article << "]";
    return os;
}

// Метаданыя зарэгістраванай катэгорыі тавараў і звязанага з ёй файла.
struct CategoryInfo
{
    int id = 0;
    std::string name;
    std::string file;
};

// Параметры камбінаванай фільтрацыі каталога па любых атрыбутах тавараў.
struct FilterCriteria
{
    std::vector<int> category_ids; // Пусты спіс азначае ўсе катэгорыі.
    int id = -1;
    std::string article;
    std::string name;
    std::string manufacturer;
    double min_price = -1.0;
    double max_price = -1.0;
    int min_qty = -1;
    int max_qty = -1;
    std::string connection;
    int min_dpi = -1;
    int max_dpi = -1;
    std::string switch_type;
    int min_refresh = -1;
    int max_refresh = -1;
    int min_tdp = -1;
    int max_tdp = -1;
    int min_clock = -1;
    int max_clock = -1;
    int min_capacity = -1;
    int max_capacity = -1;
};

// Цэнтральны клас кіравання каталогам, пошукам, справаздачамі і гісторыяй змен.
class InventoryManager
{
    std::string dir_;                             // Каталог размяшчэння файлаў даных.
    Items items_;                                 // Асноўнае сховішча аб'ектаў тавараў.
    std::map<int, CategoryInfo> categories_;      // Табліца загружаных катэгорый.
    std::stack<std::unique_ptr<Command>> history_; // Стэк выкананых каманд для адмены.
    std::stack<std::unique_ptr<Command>> redo_;   // Стэк адмененых каманд для паўторнага выканання.
    bool modified_ = false;                       // Прыкмета наяўнасці незахаваных змен.

    BinaryTree<SkuRecord> sku_tree_;                        // Глабальнае індэкснае дрэва пошуку па артыкуле.
    std::map<int, BinaryTree<MetricRecord>> category_trees_; // Дрэвы па катэгорыях па ўласнай ключавой характарыстыцы.

    std::string path(const std::string& file) const;
    bool has_article(const std::string& article) const;
    size_t index_of(const std::string& article) const;
    void push_done(std::unique_ptr<Command> cmd);
    void rebuild_tree();

public:
    explicit InventoryManager(std::string data_dir);

    size_t load_all();
    void save_all();

    int next_id(int category_id) const;
    const std::map<int, CategoryInfo>& categories() const { return categories_; }

    void add(std::unique_ptr<Component> item);
    void remove(const std::string& article);
    void edit(const std::string& article, int field_no, const std::string& value);
    void undo();
    void redo();

    const Component& find_by_article(const std::string& article) const;
    const Component* find_by_article_bst(const std::string& article) const;
    void display_sku_tree(std::ostream& os) const;
    void display_category_tree(int category_id, std::ostream& os) const;
    static std::string category_tree_metric_name(int category_id);

    std::vector<const Component*> all() const;
    std::vector<const Component*> filter_by_category(int category_id) const;
    std::vector<const Component*> filter_by_department(Department dept) const;
    std::vector<const Component*> filter_low_stock(int threshold) const;
    std::vector<const Component*> filter_by_attributes(const FilterCriteria& criteria) const;
    std::vector<const Component*> search_by_manufacturer(const std::string& text) const;
    std::vector<const Component*> search_by_name(const std::string& text) const;
    std::vector<const Component*> search_by_price(double lo, double hi) const;
    std::vector<const Component*> sorted(SortKey key, bool own_algorithm) const;

    void write_report(const std::string& file) const;

    size_t size() const { return items_.size(); }
    bool can_undo() const { return !history_.empty(); }
    bool can_redo() const { return !redo_.empty(); }
    bool modified() const { return modified_; }
};

void print_table(std::ostream& os, const std::vector<const Component*>& list);
void print_card(std::ostream& os, const Component& item);
