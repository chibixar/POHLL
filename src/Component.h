#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

// Аддзел каталога, да якога належыць камплектуючае.
enum class Department { Peripheral, Internal };

// Абстрактны базавы клас таварнай пазіцыі камп'ютарных камплектуючых.
class Component
{
protected:
    int id_ = 0;                        // Нумар запісу ў межах катэгорыі.
    std::string article_;               // Унікальны складскі артыкул тавару.
    std::string name_;                  // Мадэль і найменне вырабу.
    std::string manufacturer_;          // Назва кампаніі-вытворцы.
    double price_ = 0.0;                // Рознічны кошт за адзінку тавару.
    int quantity_ = 0;                  // Бягучая колькасць адзінак на складзе.

public:
    Component() = default;
    Component(const Component&) = default;
    Component& operator=(const Component&) = default;
    virtual ~Component() = default;

    int id() const { return id_; }
    const std::string& article() const { return article_; }
    const std::string& name() const { return name_; }
    const std::string& manufacturer() const { return manufacturer_; }
    double price() const { return price_; }
    int quantity() const { return quantity_; }
    double total() const { return price_ * quantity_; } // Сумарны кошт рэштку пазіцыі.

    void set_id(int value);
    void set_article(const std::string& value);
    void set_name(const std::string& value);
    void set_manufacturer(const std::string& value);
    void set_price(double value);
    void set_quantity(int value);

    // Чыста віртуальныя метады вызначэння катэгорыі і паліморфнага кланіравання.
    virtual int category_id() const = 0;
    virtual std::string category_name() const = 0;
    virtual Department department() const = 0;

    // Віртуальны інтэрфейс дынамічнага рэдагавання, серыялізацыі і таблічнага вываду.
    virtual std::vector<std::string> field_names() const;
    virtual void set_field(int field_no, const std::string& value);

    virtual void serialize(std::ostream& os) const;
    virtual void deserialize(std::istream& is);

    virtual void print_header(std::ostream& os) const;
    virtual void print_row(std::ostream& os) const;

    virtual std::unique_ptr<Component> clone() const = 0;

    bool operator==(const Component& other) const { return article_ == other.article_; }
};

// Чытанне аднаго поля запісу да падзельніка з праверкай цэласнасці радка.
std::string read_token(std::istream& is, const std::string& field);
