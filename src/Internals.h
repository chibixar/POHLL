#pragma once
#include "Component.h"

class InternalHardware : public Component   // Прамежкавы клас унутраных камплектуючых.
{
protected:
    int tdp_ = 65;                          // Разліковая цеплавая магутнасць у ватах.

public:
    Department department() const override { return Department::Internal; }     // Вяртанне аддзела ўнутраных кампанентаў.
    int tdp() const { return tdp_; }                                            // Вяртанне значэння цеплавыдзялення TDP.
    void set_tdp(int value);                                                    // Заданне і праверка цеплавыдзялення TDP.

    std::vector<std::string> field_names() const override;              // Спіс назваў палёў з улікам TDP.
    void set_field(int field_no, const std::string& value) override;    // Заданне значэння поля па яго нумары.
    void serialize(std::ostream& os) const override;                    // Серыялізацыя палёў у паток CSV.
    void deserialize(std::istream& is) override;                        // Дэсерыялізацыя палёў з патоку CSV.
    void print_header(std::ostream& os) const override;                 // Вывад загалоўка табліцы са слупком TDP.
    void print_row(std::ostream& os) const override;                    // Вывад радка табліцы са значэннем TDP.
};

class Processor : public InternalHardware   // Клас цэнтральнага працэсара з тактавай частатой.
{
    int clock_mhz_ = 3500;                  // Базавая тактавая частата ў мегагерцах.

public:
    int clock_mhz() const { return clock_mhz_; }    // Вяртанне тактавай частаты працэсара.
    void set_clock_mhz(int value);                  // Заданне і праверка тактавай частаты.

    int category_id() const override;                                   // Вяртанне кода катэгорыі працэсара.
    std::string category_name() const override { return "Processor"; }  // Вяртанне назвы катэгорыі працэсара.
    std::vector<std::string> field_names() const override;              // Спіс назваў палёў працэсара.
    void set_field(int field_no, const std::string& value) override;    // Заданне поля працэсара па нумары.
    void serialize(std::ostream& os) const override;                    // Серыялізацыя працэсара ў паток CSV.
    void deserialize(std::istream& is) override;                        // Дэсерыялізацыя працэсара з патоку CSV.
    void print_header(std::ostream& os) const override;                 // Вывад загалоўка табліцы для працэсара.
    void print_row(std::ostream& os) const override;                    // Вывад радка табліцы з данымі працэсара.
    std::unique_ptr<Component> clone() const override;                  // Стварэнне паліморфнай копіі працэсара.
};

class RAM : public InternalHardware     // Клас модуля аператыўнай памяці з аб'ёмам.
{
    int capacity_gb_ = 16;              // Аб'ём модуля памяці ў гігабайтах.

public:
    int capacity_gb() const { return capacity_gb_; }    // Вяртанне аб'ёму модуля памяці.
    void set_capacity_gb(int value);                    // Заданне і праверка аб'ёму памяці.

    int category_id() const override;                                   // Вяртанне кода катэгорыі памяці.
    std::string category_name() const override { return "RAM"; }        // Вяртанне назвы катэгорыі памяці.
    std::vector<std::string> field_names() const override;              // Спіс назваў палёў модуля памяці.
    void set_field(int field_no, const std::string& value) override;    // Заданне поля памяці па нумары.
    void serialize(std::ostream& os) const override;                    // Серыялізацыя модуля памяці ў CSV.
    void deserialize(std::istream& is) override;                        // Дэсерыялізацыя модуля памяці з CSV.
    void print_header(std::ostream& os) const override;                 // Вывад загалоўка табліцы для памяці.
    void print_row(std::ostream& os) const override;                    // Вывад радка табліцы з данымі памяці.
    std::unique_ptr<Component> clone() const override;                  // Стварэнне паліморфнай копіі модуля памяці.
};
