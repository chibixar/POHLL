#include "Peripherals.h"
#include "constants.h"
#include "exceptions.h"
#include "validation.h"
#include <algorithm>
#include <array>
#include <iomanip>
#include <istream>
#include <ostream>

void PeripheralDevice::set_connection(const std::string& value)
{
    static const std::array<std::string, 4> allowed = {"USB", "Wireless", "HDMI", "DisplayPort"};   // Спіс дапушчальных інтэрфейсаў.
    if (std::find(allowed.begin(), allowed.end(), value) == allowed.end())                          // Праверка наяўнасці ў спісе.
        throw ValidationException("Connection must be: USB, Wireless, HDMI, or DisplayPort.");      // Памылка некарэктнага інтэрфейсу.
    connection_ = value;                                                                            // Захаванне тыпу падключэння.
}

std::vector<std::string> PeripheralDevice::field_names() const
{
    auto names = Component::field_names();      // Атрыманне базавых палёў кампанента.
    names.push_back("Interface Connection");    // Даданне назвы поля інтэрфейсу.
    return names;
}

void PeripheralDevice::set_field(int field_no, const std::string& value)
{
    if (field_no == 5)                          // Апрацоўка пятага поля інтэрфейсу.
        set_connection(trim(value));            // Ачыстка прабелаў і праверка значэння.
    else
        Component::set_field(field_no, value);  // Перадача астатніх палёў у базавы клас.
}

void PeripheralDevice::serialize(std::ostream& os) const
{
    Component::serialize(os);   // Запіс базавых палёў кампанента.
    os << ';' << connection_;   // Дапісванне тыпу падключэння.
}

void PeripheralDevice::deserialize(std::istream& is)
{
    Component::deserialize(is);                     // Чытанне базавых палёў кампанента.
    set_connection(read_token(is, "Connection"));   // Чытанне і валідацыя тыпу падключэння.
}

void PeripheralDevice::print_header(std::ostream& os) const
{
    Component::print_header(os);                                // Вывад базавых слупкоў загалоўка.
    os << "  " << std::left << std::setw(14) << "Interface";    // Даданне слупка інтэрфейсу.
}

void PeripheralDevice::print_row(std::ostream& os) const
{
    Component::print_row(os);                                   // Вывад базавых значэнняў радка.
    os << "  " << std::left << std::setw(14) << connection_;    // Вывад інтэрфейсу падключэння.
}

void Mouse::set_dpi(int value)
{
    check_range(value, MIN_DPI, MAX_DPI, "Sensor DPI");     // Праверка дапушчальнага дыяпазону DPI.
    dpi_ = value;                                           // Захаванне адчувальнасці сэнсара.
}

int Mouse::category_id() const { return CAT_MOUSE; }    // Вяртанне канстанты катэгорыі мышы.

std::vector<std::string> Mouse::field_names() const
{
    auto names = PeripheralDevice::field_names();   // Атрыманне палёў перыферыйнай прылады.
    names.push_back("Max DPI");                     // Даданне назвы поля DPI.
    return names;
}

void Mouse::set_field(int field_no, const std::string& value)
{
    if (field_no == 6)                                  // Апрацоўка шостага поля DPI.
        set_dpi(parse_int(value, "DPI"));               // Парсінг і ўстаноўка DPI.
    else
        PeripheralDevice::set_field(field_no, value);   // Дэлегаванне астатніх палёў бацькоўскаму класу.
}

void Mouse::serialize(std::ostream& os) const
{
    PeripheralDevice::serialize(os);    // Запіс палёў бацькоўскага класа.
    os << ';' << dpi_;                  // Дапісванне значэння DPI.
}

void Mouse::deserialize(std::istream& is)
{
    PeripheralDevice::deserialize(is);                  // Чытанне палёў бацькоўскага класа.
    set_dpi(parse_int(read_token(is, "DPI"), "DPI"));   // Чытанне і валідацыя токена DPI.
}

void Mouse::print_header(std::ostream& os) const
{
    PeripheralDevice::print_header(os);                 // Вывад загалоўка бацькоўскага класа.
    os << "  " << std::left << std::setw(8) << "DPI";   // Даданне слупка DPI.
}

void Mouse::print_row(std::ostream& os) const
{
    PeripheralDevice::print_row(os);                    // Вывад радка бацькоўскага класа.
    os << "  " << std::left << std::setw(8) << dpi_;    // Вывад значэння DPI.
}

std::unique_ptr<Component> Mouse::clone() const { return std::make_unique<Mouse>(*this); }  // Глыбокае капіраванне аб'екта мышы.

void Keyboard::set_switch_type(const std::string& value)
{
    check_text(value, "Switch Type", NAME_LEN);     // Праверка тэксту тыпу пераключальнікаў.
    switch_type_ = value;                           // Захаванне тыпу пераключальнікаў.
}

int Keyboard::category_id() const { return CAT_KEYBOARD; }  // Вяртанне канстанты катэгорыі клавіятуры.

std::vector<std::string> Keyboard::field_names() const
{
    auto names = PeripheralDevice::field_names();   // Атрыманне палёў перыферыйнай прылады.
    names.push_back("Switch Mechanism");            // Даданне назвы поля пераключальнікаў.
    return names;
}

void Keyboard::set_field(int field_no, const std::string& value)
{
    if (field_no == 6)                                  // Апрацоўка шостага поля пераключальнікаў.
        set_switch_type(trim(value));                   // Ачыстка прабелаў і запіс тыпу.
    else
        PeripheralDevice::set_field(field_no, value);   // Дэлегаванне астатніх палёў бацькоўскаму класу.
}

void Keyboard::serialize(std::ostream& os) const
{
    PeripheralDevice::serialize(os);    // Запіс палёў бацькоўскага класа.
    os << ';' << switch_type_;          // Дапісванне тыпу пераключальнікаў.
}

void Keyboard::deserialize(std::istream& is)
{
    PeripheralDevice::deserialize(is);                  // Чытанне палёў бацькоўскага класа.
    set_switch_type(read_token(is, "Switch Type"));     // Чытанне і валідацыя тыпу пераключальнікаў.
}

void Keyboard::print_header(std::ostream& os) const
{
    PeripheralDevice::print_header(os);                         // Вывад загалоўка бацькоўскага класа.
    os << "  " << std::left << std::setw(16) << "Switches";     // Даданне слупка пераключальнікаў.
}

void Keyboard::print_row(std::ostream& os) const
{
    PeripheralDevice::print_row(os);                            // Вывад радка бацькоўскага класа.
    os << "  " << std::left << std::setw(16) << switch_type_;   // Вывад тыпу пераключальнікаў.
}

std::unique_ptr<Component> Keyboard::clone() const { return std::make_unique<Keyboard>(*this); }    // Глыбокае капіраванне аб'екта клавіятуры.

void Monitor::set_refresh_rate(int value)
{
    check_range(value, MIN_REFRESH, MAX_REFRESH, "Refresh Rate");   // Праверка дыяпазону частаты абнаўлення.
    refresh_rate_ = value;                                          // Захаванне частаты абнаўлення экрана.
}

int Monitor::category_id() const { return CAT_MONITOR; }    // Вяртанне канстанты катэгорыі манітора.

std::vector<std::string> Monitor::field_names() const
{
    auto names = PeripheralDevice::field_names();   // Атрыманне палёў перыферыйнай прылады.
    names.push_back("Refresh Rate (Hz)");           // Даданне назвы поля частаты абнаўлення.
    return names;
}

void Monitor::set_field(int field_no, const std::string& value)
{
    if (field_no == 6)                                          // Апрацоўка шостага поля частаты абнаўлення.
        set_refresh_rate(parse_int(value, "Refresh Rate"));     // Парсінг і запіс частаты.
    else
        PeripheralDevice::set_field(field_no, value);           // Дэлегаванне астатніх палёў бацькоўскаму класу.
}

void Monitor::serialize(std::ostream& os) const
{
    PeripheralDevice::serialize(os);    // Запіс палёў бацькоўскага класа.
    os << ';' << refresh_rate_;         // Дапісванне частаты абнаўлення.
}

void Monitor::deserialize(std::istream& is)
{
    PeripheralDevice::deserialize(is);                                              // Чытанне палёў бацькоўскага класа.
    set_refresh_rate(parse_int(read_token(is, "Refresh Rate"), "Refresh Rate"));    // Чытанне і валідацыя частаты.
}

void Monitor::print_header(std::ostream& os) const
{
    PeripheralDevice::print_header(os);                     // Вывад загалоўка бацькоўскага класа.
    os << "  " << std::left << std::setw(8) << "Refresh";   // Даданне слупка частаты.
}

void Monitor::print_row(std::ostream& os) const
{
    PeripheralDevice::print_row(os);                                                    // Вывад радка бацькоўскага класа.
    os << "  " << std::left << std::setw(8) << (std::to_string(refresh_rate_) + "Hz");  // Вывад частаты ў герцах.
}

std::unique_ptr<Component> Monitor::clone() const { return std::make_unique<Monitor>(*this); }  // Глыбокае капіраванне аб'екта манітора.
