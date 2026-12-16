#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

enum class Department { Peripheral, Internal };     // Аддзел каталога, да якога належыць камплектуючае.

class Component                 // Абстрактны базавы клас таварнай пазіцыі камп'ютарных камплектуючых.
{
protected:
    int id_ = 0;                // Нумар запісу ў межах катэгорыі.
    std::string article_;       // Унікальны складскі артыкул тавару.
    std::string name_;          // Мадэль і найменне вырабу.
    std::string manufacturer_;  // Назва кампаніі-вытворцы.
    double price_ = 0.0;        // Рознічны кошт за адзінку тавару.
    int quantity_ = 0;          // Бягучая колькасць адзінак на складзе.

public:
    Component() = default;                              // Канструктар па змаўчанні.
    Component(const Component&) = default;              // Канструктар капіявання.
    Component& operator=(const Component&) = default;   // Аператар капіравальнага прысвойвання.
    virtual ~Component() = default;                     // Віртуальны дэструктар для бяспечнага выдалення нашчадкаў.

    int id() const { return id_; }                                      // Атрыманне нумара запісу.
    const std::string& article() const { return article_; }             // Атрыманне артыкула.
    const std::string& name() const { return name_; }                   // Атрыманне наймення вырабу.
    const std::string& manufacturer() const { return manufacturer_; }   // Атрыманне вытворцы.
    double price() const { return price_; }                             // Атрыманне кошту за адзінку.
    int quantity() const { return quantity_; }                          // Атрыманне колькасці на складзе.
    double total() const { return price_ * quantity_; }                 // Сумарны кошт рэштку пазіцыі.

    void set_id(int value);                             // Усталяванне нумара запісу з праверкай дыяпазону.
    void set_article(const std::string& value);         // Усталяванне артыкула з праверкай тэксту.
    void set_name(const std::string& value);            // Усталяванне найменню з праверкай тэксту.
    void set_manufacturer(const std::string& value);    // Усталяванне вытворцы з праверкай тэксту.
    void set_price(double value);                       // Усталяванне кошту з праверкай дыяпазону.
    void set_quantity(int value);                       // Усталяванне колькасці з праверкай дыяпазону.

    virtual int category_id() const = 0;            // Чыста віртуальны метад: код катэгорыі.
    virtual std::string category_name() const = 0;  // Чыста віртуальны метад: назва катэгорыі.
    virtual Department department() const = 0;      // Чыста віртуальны метад: аддзел каталога.

    virtual std::vector<std::string> field_names() const;               // Назвы рэдагуемых палёў для меню.
    virtual void set_field(int field_no, const std::string& value);     // Змена поля па яго нумары.

    virtual void serialize(std::ostream& os) const;     // Запіс палёў у тэкставы паток.
    virtual void deserialize(std::istream& is);         // Чытанне палёў з тэкставага патоку.

    virtual void print_header(std::ostream& os) const;  // Вывад загалоўка табліцы.
    virtual void print_row(std::ostream& os) const;     // Вывад радка табліцы.

    virtual std::unique_ptr<Component> clone() const = 0;   // Чыста віртуальнае паліморфнае кланіраванне.

    bool operator==(const Component& other) const { return article_ == other.article_; }    // Параўнанне па артыкуле.
};

std::string read_token(std::istream& is, const std::string& field);     // Чытанне поля запісу да падзельніка.
