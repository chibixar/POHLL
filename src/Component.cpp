#include "Component.h"
#include "constants.h"
#include "exceptions.h"
#include "validation.h"
#include <iomanip>
#include <istream>
#include <ostream>

void Component::set_id(int value)
{
    check_range(value, 1, 1'000'000, "ID");     // Праверка дапушчальнага дыяпазону нумара.
    id_ = value;                                // Захаванне праверанага значэння.
}

void Component::set_article(const std::string& value)
{
    check_text(value, "Article / SKU", ARTICLE_LEN);    // Праверка тэксту і яго даўжыні.
    article_ = value;                                   // Захаванне праверанага значэння.
}

void Component::set_name(const std::string& value)
{
    check_text(value, "Product Name", NAME_LEN);    // Праверка тэксту і яго даўжыні.
    name_ = value;                                  // Захаванне праверанага значэння.
}

void Component::set_manufacturer(const std::string& value)
{
    check_text(value, "Manufacturer", NAME_LEN);    // Праверка тэксту і яго даўжыні.
    manufacturer_ = value;                          // Захаванне праверанага значэння.
}

void Component::set_price(double value)
{
    check_range(value, MIN_PRICE, MAX_PRICE, "Unit Price");     // Праверка дапушчальнага кошту.
    price_ = value;                                             // Захаванне праверанага значэння.
}

void Component::set_quantity(int value)
{
    check_range(value, MIN_QUANTITY, MAX_QUANTITY, "Stock Quantity");   // Праверка колькасці.
    quantity_ = value;                                                  // Захаванне праверанага значэння.
}

std::vector<std::string> Component::field_names() const
{
    return {"Price ($)", "Quantity", "Product Name", "Manufacturer"};   // Назвы базавых палёў.
}

void Component::set_field(int field_no, const std::string& value)
{
    switch (field_no)                                               // Выбар поля па парадкавым нумары.
    {
    case 1: set_price(parse_double(value, "Price")); break;         // Кошт.
    case 2: set_quantity(parse_int(value, "Quantity")); break;      // Колькасць.
    case 3: set_name(trim(value)); break;                           // Найменне.
    case 4: set_manufacturer(trim(value)); break;                   // Вытворца.
    default: throw ValidationException("Invalid field index.");     // Недапушчальны нумар поля.
    }
}

std::string read_token(std::istream& is, const std::string& field)
{
    std::string token;                                          // Бягучае поле запісу.
    if (!std::getline(is, token, ';'))                          // Чытанне да кропкі з коскай.
        throw FileException("Missing record field: " + field);  // Поле адсутнічае ў радку.
    return trim(token);                                         // Вяртанне поля без прабелаў па краях.
}

void Component::serialize(std::ostream& os) const
{
    os << id_ << ';' << article_ << ';' << name_ << ';' << manufacturer_ << ';'     // Запіс палёў праз ';'.
       << format_double(price_, 2) << ';' << quantity_;                             // Кошт з дзвюма лічбамі пасля коскі.
}

void Component::deserialize(std::istream& is)
{
    set_id(parse_int(read_token(is, "ID"), "ID"));                      // Чытанне і праверка нумара.
    set_article(read_token(is, "Article"));                             // Чытанне і праверка артыкула.
    set_name(read_token(is, "Product Name"));                           // Чытанне і праверка найменню.
    set_manufacturer(read_token(is, "Manufacturer"));                   // Чытанне і праверка вытворцы.
    set_price(parse_double(read_token(is, "Price"), "Price"));          // Чытанне і праверка кошту.
    set_quantity(parse_int(read_token(is, "Quantity"), "Quantity"));    // Чытанне і праверка колькасці.
}

void Component::print_header(std::ostream& os) const
{
    os << std::left << std::setw(6)  << "ID"    // Выраўноўванне злева, шырыня 6.
       << std::setw(12) << "SKU"                // Слупок артыкула.
       << std::setw(30) << "Product Name"       // Слупок найменню.
       << std::setw(18) << "Manufacturer"       // Слупок вытворцы.
       << std::right                            // Лікавыя слупкі выраўноўваюцца справа.
       << std::setw(10) << "Price ($)"          // Слупок кошту.
       << std::setw(7)  << "Stock";             // Слупок колькасці.
}

void Component::print_row(std::ostream& os) const
{
    os << std::left << std::setw(6)  << id_             // Выраўноўванне злева, шырыня 6.
       << std::setw(12) << article_                     // Артыкул.
       << std::setw(30) << name_                        // Найменне.
       << std::setw(18) << manufacturer_                // Вытворца.
       << std::right                                    // Лікавыя слупкі выраўноўваюцца справа.
       << std::setw(10) << format_double(price_, 2)     // Кошт з двума знакамі пасля коскі.
       << std::setw(7)  << quantity_;                   // Колькасць на складзе.
}
