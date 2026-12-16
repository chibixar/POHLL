#pragma once
#include "Command.h"
#include "Component.h"
#include "tree.h"
#include <map>
#include <memory>
#include <stack>
#include <string>
#include <vector>

enum class SortKey { Price = 1, Name = 2, Quantity = 3, TotalValue = 4 };   // Крытэрыі сартавання пазіцый каталога.

struct SkuRecord                            // Індэксны запіс для пошуку тавару па артыкуле ў дрэве.
{
    std::string article;                    // Унікальны артыкул як ключ параўнання.
    const Component* component = nullptr;   // Невалодаючы ўказальнік на аб'ект тавару.

    bool operator<(const SkuRecord& o) const { return article < o.article; }    // Параўнанне запісаў па артыкуле для дрэва.
    bool operator==(const SkuRecord& o) const { return article == o.article; }  // Праверка роўнасці запісаў па артыкуле.
};

inline std::ostream& operator<<(std::ostream& os, const SkuRecord& r)   // Фарматаваны вывад запісу артыкула ў паток.
{
    os << "[" << r.article << "]";
    return os;
}

struct MetricRecord                         // Індэксны запіс дрэва катэгорыі па ключавой характарыстыцы.
{
    double metric = 0.0;                    // Значэнне ключавой характарыстыкі катэгорыі.
    std::string label;                      // Адфарматаваны подпіс значэння характарыстыкі.
    std::string article;                    // Артыкул для развязвання роўных значэнняў.
    const Component* component = nullptr;   // Невалодаючы ўказальнік на тавар.

    bool operator<(const MetricRecord& o) const     // Параўнанне запісаў па метрыцы і артыкуле.
    {
        return metric != o.metric ? metric < o.metric : article < o.article;
    }
    bool operator==(const MetricRecord& o) const    // Праверка роўнасці запісаў па метрыцы і артыкуле.
    {
        return metric == o.metric && article == o.article;
    }
};

inline std::ostream& operator<<(std::ostream& os, const MetricRecord& r)    // Фарматаваны вывад метрычнага запісу ў паток.
{
    os << "[" << r.label << " | " << r.article << "]";
    return os;
}

struct CategoryInfo     // Метаданыя зарэгістраванай катэгорыі і яе файла.
{
    int id = 0;         // Унікальны ідэнтыфікатар катэгорыі.
    std::string name;   // Назва катэгорыі тавараў.
    std::string file;   // Імя файла даных катэгорыі.
};

struct FilterCriteria               // Параметры камбінаванай фільтрацыі каталога па атрыбутах.
{
    std::vector<int> category_ids;  // Спіс ID катэгорый (пусты азначае ўсе).
    int id = -1;                    // Фільтр па ідэнтыфікатары тавару.
    std::string article;            // Падрадок для пошуку па артыкуле.
    std::string name;               // Падрадок для пошуку па назве.
    std::string manufacturer;       // Падрадок для пошуку па вытворцы.
    double min_price = -1.0;        // Мінімальная цана тавару.
    double max_price = -1.0;        // Максімальная цана тавару.
    int min_qty = -1;               // Мінімальная колькасць на складзе.
    int max_qty = -1;               // Максімальная колькасць на складзе.
    std::string connection;         // Падрадок інтэрфейсу падключэння перыферыі.
    int min_dpi = -1;               // Мінімальнае разрозненне сэнсара мышы.
    int max_dpi = -1;               // Максімальнае разрозненне сэнсара мышы.
    std::string switch_type;        // Падрадок тыпу пераключальнікаў клавіятуры.
    int min_refresh = -1;           // Мінімальная частата абнаўлення манітора.
    int max_refresh = -1;           // Максімальная частата абнаўлення манітора.
    int min_tdp = -1;               // Мінімальнае цеплавыдзяленне (TDP).
    int max_tdp = -1;               // Максімальнае цеплавыдзяленне (TDP).
    int min_clock = -1;             // Мінімальная тактавая частата працэсара.
    int max_clock = -1;             // Максімальная тактавая частата працэсара.
    int min_capacity = -1;          // Мінімальны аб'ём аператыўнай памяці.
    int max_capacity = -1;          // Максімальны аб'ём аператыўнай памяці.
};

class InventoryManager                              // Цэнтральны клас кіравання каталогам, пошукам і гісторыяй.
{
    std::string dir_;                               // Каталог размяшчэння файлаў даных.
    Items items_;                                   // Асноўнае сховішча аб'ектаў тавараў.
    std::map<int, CategoryInfo> categories_;        // Табліца загружаных катэгорый.
    std::stack<std::unique_ptr<Command>> history_;  // Стэк выкананых каманд для адмены.
    std::stack<std::unique_ptr<Command>> redo_;     // Стэк адмененых каманд для паўтору.
    bool modified_ = false;                         // Прыкмета наяўнасці незахаваных змен.
    std::vector<const Component*> selection_;       // Бягучая выбарка тавараў.
    bool has_selection_ = false;                    // Прыкмета наяўнасці актыўнай выбаркі.

    BinaryTree<SkuRecord> sku_tree_;                            // Глабальнае індэкснае дрэва пошуку па артыкуле.
    std::map<int, BinaryTree<MetricRecord>> category_trees_;    // Дрэвы катэгорый па ключавой характарыстыцы.

    std::string path(const std::string& file) const;        // Фарміраванне поўнага шляху да файла даных.
    bool has_article(const std::string& article) const;     // Праверка наяўнасці артыкула ў індэксным дрэве.
    size_t index_of(const std::string& article) const;      // Пошук індэкса тавару ў кантэйнеры па артыкуле.
    void push_done(std::unique_ptr<Command> cmd);           // Захаванне каманды ў гісторыі і абнаўленне індэксаў.
    void rebuild_tree();                                    // Перабудова бінарных дрэў пошуку.

public:
    explicit InventoryManager(std::string data_dir);    // Ініцыялізацыя менеджара каталогам файлаў даных.

    size_t load_all();  // Загрузка катэгорый і ўсіх файлаў тавараў.
    void save_all();    // Захаванне каталога па файлах катэгорый.

    int next_id(int category_id) const;                                             // Вылічэнне наступнага вольнага ID у катэгорыі.
    const std::map<int, CategoryInfo>& categories() const { return categories_; }   // Атрыманне табліцы загружаных катэгорый.

    void add(std::unique_ptr<Component> item);                                      // Даданне новага тавару праз каманду.
    void remove(const std::string& article);                                        // Выдаленне тавару па артыкуле праз каманду.
    void edit(const std::string& article, int field_no, const std::string& value);  // Рэдагаванне поля тавару праз каманду.
    void undo();                                                                    // Адмена апошняй выкананай аперацыі.
    void redo();                                                                    // Паўтор апошняй адмененай аперацыі.

    const Component& find_by_article(const std::string& article) const;         // Пошук тавару па артыкуле з выключэннем пры адсутнасці.
    const Component* find_by_article_bst(const std::string& article) const;     // Пошук указальніка на тавар у бінарным дрэве.
    void display_sku_tree(std::ostream& os) const;                              // Візуалізацыя глабальнага дрэва артыкулаў.
    void display_category_tree(int category_id, std::ostream& os) const;        // Візуалізацыя дрэва абранай катэгорыі.
    static std::string category_tree_metric_name(int category_id);              // Назва ключавой метрыкі дрэва катэгорыі.

    std::vector<const Component*> all() const;                                                                                                      // Атрыманне спіса ўказальнікаў на ўсе тавары.
    std::vector<const Component*> filter_by_category(int category_id) const;                                                                        // Фільтрацыя тавараў па катэгорыі.
    std::vector<const Component*> filter_by_department(Department dept) const;                                                                      // Фільтрацыя тавараў па аддзеле.
    std::vector<const Component*> filter_low_stock(int threshold) const;                                                                            // Фільтрацыя пазіцый з нізкім рэшткам.
    std::vector<const Component*> filter_by_attributes(const FilterCriteria& criteria) const;                                                       // Камбінаваная фільтрацыя па атрыбутах.
    std::vector<const Component*> search_by_manufacturer(const std::string& text) const;                                                            // Пошук тавараў па падрадку вытворцы.
    std::vector<const Component*> search_by_name(const std::string& text) const;                                                                    // Пошук тавараў па падрадку назвы.
    std::vector<const Component*> search_by_price(double lo, double hi) const;                                                                      // Пошук тавараў у дыяпазоне цэн.
    std::vector<const Component*> sorted(SortKey key, bool own_algorithm, bool ascending = true) const;                                             // Атрыманне адсартаванага спіса ўсяго каталога.
    static std::vector<const Component*> sort_list(std::vector<const Component*> list, SortKey key, bool own_algorithm, bool ascending = true);     // Сартаванне адвольнага спіса тавараў.

    void set_selection(std::vector<const Component*> list);                         // Захаванне спіса як бягучай выбаркі.
    void clear_selection();                                                         // Скід бягучай выбаркі.
    const std::vector<const Component*>& selection() const { return selection_; }   // Атрыманне бягучай выбаркі.
    bool has_selection() const { return has_selection_; }                           // Праверка наяўнасці актыўнай выбаркі.
    void refine_selection(const FilterCriteria& criteria);                          // Удакладненне бягучай выбаркі фільтрам.
    void sort_selection(SortKey key, bool own_algorithm, bool ascending = true);    // Сартаванне бягучай выбаркі.

    void write_report(const std::string& file) const;                                               // Экспарт справаздачы па ўсім каталогу.
    void write_report(const std::string& file, const std::vector<const Component*>& list) const;    // Экспарт справаздачы па зададзеным спісе.

    size_t size() const { return items_.size(); }           // Атрыманне колькасці тавараў у каталогу.
    bool can_undo() const { return !history_.empty(); }     // Праверка магчымасці адмены дзеяння.
    bool can_redo() const { return !redo_.empty(); }        // Праверка магчымасці паўтору дзеяння.
    bool modified() const { return modified_; }             // Праверка наяўнасці незахаваных змен.
};

void print_table(std::ostream& os, const std::vector<const Component*>& list);  // Таблічны вывад спіса тавараў па катэгорыях.
void print_card(std::ostream& os, const Component& item);                       // Вывад падрабязнай карткі тавару ў рамцы.
