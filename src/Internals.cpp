#include "Internals.h"
#include "constants.h"
#include "exceptions.h"
#include "validation.h"
#include <iomanip>
#include <istream>
#include <ostream>

void InternalHardware::set_tdp(int value)
{
    check_range(value, MIN_TDP, MAX_TDP, "TDP");    // Праверка межаў цеплавыдзялення.
    tdp_ = value;                                   // Захаванне праверанага значэння TDP.
}

std::vector<std::string> InternalHardware::field_names() const
{
    auto names = Component::field_names();  // Атрыманне базавых палёў кампанента.
    names.push_back("Power TDP (Watts)");   // Даданне назвы поля цеплапакета.
    return names;
}

void InternalHardware::set_field(int field_no, const std::string& value)
{
    if (field_no == 5)                          // Апрацоўка пятага поля цеплапакета.
        set_tdp(parse_int(value, "TDP"));       // Парсінг і ўстаноўка TDP.
    else
        Component::set_field(field_no, value);  // Перадача астатніх палёў у базавы клас.
}

void InternalHardware::serialize(std::ostream& os) const
{
    Component::serialize(os);   // Запіс базавых палёў кампанента.
    os << ';' << tdp_;          // Дапісванне значэння TDP праз кропку з коскай.
}

void InternalHardware::deserialize(std::istream& is)
{
    Component::deserialize(is);                         // Чытанне базавых палёў кампанента.
    set_tdp(parse_int(read_token(is, "TDP"), "TDP"));   // Чытанне і валідацыя токена TDP.
}

void InternalHardware::print_header(std::ostream& os) const
{
    Component::print_header(os);                            // Вывад базавых слупкоў загалоўка.
    os << "  " << std::left << std::setw(8) << "TDP (W)";   // Даданне загалоўка слупка TDP.
}

void InternalHardware::print_row(std::ostream& os) const
{
    Component::print_row(os);                                                   // Вывад базавых значэнняў радка.
    os << "  " << std::left << std::setw(8) << (std::to_string(tdp_) + "W");    // Вывад TDP з адзінкай вымярэння.
}

void Processor::set_clock_mhz(int value)
{
    check_range(value, MIN_CLOCK, MAX_CLOCK, "Base Clock");     // Праверка дапушчальнага дыяпазону частаты.
    clock_mhz_ = value;                                         // Захаванне базавай частаты працэсара.
}

int Processor::category_id() const { return CAT_PROCESSOR; }    // Вяртанне канстанты катэгорыі працэсара.

std::vector<std::string> Processor::field_names() const
{
    auto names = InternalHardware::field_names();   // Атрыманне палёў унутраных кампанентаў.
    names.push_back("Clock Speed (MHz)");           // Даданне назвы поля тактавай частаты.
    return names;
}

void Processor::set_field(int field_no, const std::string& value)
{
    if (field_no == 6)                                      // Апрацоўка шостага поля тактавай частаты.
        set_clock_mhz(parse_int(value, "Clock Speed"));     // Парсінг і запіс частаты.
    else
        InternalHardware::set_field(field_no, value);       // Дэлегаванне астатніх палёў бацькоўскаму класу.
}

void Processor::serialize(std::ostream& os) const
{
    InternalHardware::serialize(os);    // Запіс палёў бацькоўскага класа.
    os << ';' << clock_mhz_;            // Дапісванне частаты працэсара.
}

void Processor::deserialize(std::istream& is)
{
    InternalHardware::deserialize(is);                                          // Чытанне палёў бацькоўскага класа.
    set_clock_mhz(parse_int(read_token(is, "Clock Speed"), "Clock Speed"));     // Чытанне і валідацыя частаты.
}

void Processor::print_header(std::ostream& os) const
{
    InternalHardware::print_header(os);                         // Вывад загалоўка бацькоўскага класа.
    os << "  " << std::left << std::setw(10) << "Clock (MHz)";  // Даданне слупка частаты.
}

void Processor::print_row(std::ostream& os) const
{
    InternalHardware::print_row(os);                                                    // Вывад радка бацькоўскага класа.
    os << "  " << std::left << std::setw(10) << (std::to_string(clock_mhz_) + " MHz");  // Вывад частаты ў мегагерцах.
}

std::unique_ptr<Component> Processor::clone() const { return std::make_unique<Processor>(*this); }  // Глыбокае капіраванне аб'екта працэсара.

void RAM::set_capacity_gb(int value)
{
    check_range(value, MIN_CAPACITY, MAX_CAPACITY, "Module Capacity");  // Праверка дыяпазону аб'ёму памяці.
    capacity_gb_ = value;                                               // Захаванне аб'ёму модуля памяці.
}

int RAM::category_id() const { return CAT_RAM; }    // Вяртанне канстанты катэгорыі памяці.

std::vector<std::string> RAM::field_names() const
{
    auto names = InternalHardware::field_names();   // Атрыманне палёў унутраных кампанентаў.
    names.push_back("Capacity (GB)");               // Даданне назвы поля аб'ёму памяці.
    return names;
}

void RAM::set_field(int field_no, const std::string& value)
{
    if (field_no == 6)                                  // Апрацоўка шостага поля аб'ёму памяці.
        set_capacity_gb(parse_int(value, "Capacity"));  // Парсінг і запіс аб'ёму.
    else
        InternalHardware::set_field(field_no, value);   // Дэлегаванне астатніх палёў бацькоўскаму класу.
}

void RAM::serialize(std::ostream& os) const
{
    InternalHardware::serialize(os);    // Запіс палёў бацькоўскага класа.
    os << ';' << capacity_gb_;          // Дапісванне аб'ёму модуля памяці.
}

void RAM::deserialize(std::istream& is)
{
    InternalHardware::deserialize(is);                                      // Чытанне палёў бацькоўскага класа.
    set_capacity_gb(parse_int(read_token(is, "Capacity"), "Capacity"));     // Чытанне і валідацыя аб'ёму памяці.
}

void RAM::print_header(std::ostream& os) const
{
    InternalHardware::print_header(os);                         // Вывад загалоўка бацькоўскага класа.
    os << "  " << std::left << std::setw(10) << "Size (GB)";    // Даданне слупка аб'ёму памяці.
}

void RAM::print_row(std::ostream& os) const
{
    InternalHardware::print_row(os);                                                        // Вывад радка бацькоўскага класа.
    os << "  " << std::left << std::setw(10) << (std::to_string(capacity_gb_) + " GB");     // Вывад аб'ёму ў гігабайтах.
}

std::unique_ptr<Component> RAM::clone() const { return std::make_unique<RAM>(*this); }  // Глыбокае капіраванне аб'екта памяці.
