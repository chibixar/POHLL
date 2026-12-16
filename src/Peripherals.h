#pragma once
#include "Component.h"

class PeripheralDevice : public Component   // Прамежкавы клас перыферыйных прылад.
{
protected:
    std::string connection_ = "USB";        // Тып інтэрфейсу падключэння прылады.

public:
    Department department() const override { return Department::Peripheral; }   // Вяртанне аддзела перыферыйных прылад.
    const std::string& connection() const { return connection_; }               // Вяртанне тыпу інтэрфейсу падключэння.
    void set_connection(const std::string& value);                              // Заданне і праверка тыпу падключэння.

    std::vector<std::string> field_names() const override;              // Спіс назваў палёў з інтэрфейсам.
    void set_field(int field_no, const std::string& value) override;    // Заданне значэння поля па нумары.
    void serialize(std::ostream& os) const override;                    // Серыялізацыя палёў у паток CSV.
    void deserialize(std::istream& is) override;                        // Дэсерыялізацыя палёў з патоку CSV.
    void print_header(std::ostream& os) const override;                 // Вывад загалоўка са слупком інтэрфейсу.
    void print_row(std::ostream& os) const override;                    // Вывад радка са значэннем інтэрфейсу.
};

class Mouse : public PeripheralDevice   // Клас камп'ютарнай мышы з адчувальнасцю DPI.
{
    int dpi_ = 800;                     // Максімальная раздзяляльная здольнасць сэнсара.

public:
    int dpi() const { return dpi_; }    // Вяртанне значэння адчувальнасці сэнсара.
    void set_dpi(int value);            // Заданне і праверка адчувальнасці DPI.

    int category_id() const override;                                   // Вяртанне кода катэгорыі мышы.
    std::string category_name() const override { return "Mouse"; }      // Вяртанне назвы катэгорыі мышы.
    std::vector<std::string> field_names() const override;              // Спіс назваў палёў камп'ютарнай мышы.
    void set_field(int field_no, const std::string& value) override;    // Заданне поля мышы па яго нумары.
    void serialize(std::ostream& os) const override;                    // Серыялізацыя мышы ў паток CSV.
    void deserialize(std::istream& is) override;                        // Дэсерыялізацыя мышы з патоку CSV.
    void print_header(std::ostream& os) const override;                 // Вывад загалоўка табліцы для мышы.
    void print_row(std::ostream& os) const override;                    // Вывад радка табліцы з данымі мышы.
    std::unique_ptr<Component> clone() const override;                  // Стварэнне паліморфнай копіі мышы.
};

class Keyboard : public PeripheralDevice        // Клас клавіятуры з тыпам пераключальнікаў.
{
    std::string switch_type_ = "Mechanical";    // Тып клавішных пераключальнікаў.

public:
    const std::string& switch_type() const { return switch_type_; }     // Вяртанне тыпу пераключальнікаў.
    void set_switch_type(const std::string& value);                     // Заданне і праверка тыпу пераключальнікаў.

    int category_id() const override;                                   // Вяртанне кода катэгорыі клавіятуры.
    std::string category_name() const override { return "Keyboard"; }   // Вяртанне назвы катэгорыі клавіятуры.
    std::vector<std::string> field_names() const override;              // Спіс назваў палёў клавіятуры.
    void set_field(int field_no, const std::string& value) override;    // Заданне поля клавіятуры па нумары.
    void serialize(std::ostream& os) const override;                    // Серыялізацыя клавіятуры ў паток CSV.
    void deserialize(std::istream& is) override;                        // Дэсерыялізацыя клавіятуры з патоку CSV.
    void print_header(std::ostream& os) const override;                 // Вывад загалоўка табліцы для клавіятуры.
    void print_row(std::ostream& os) const override;                    // Вывад радка табліцы з данымі клавіятуры.
    std::unique_ptr<Component> clone() const override;                  // Стварэнне паліморфнай копіі клавіятуры.
};

class Monitor : public PeripheralDevice     // Клас манітора з частатой абнаўлення экрана.
{
    int refresh_rate_ = 60;                 // Частата абнаўлення кадраў у герцах.

public:
    int refresh_rate() const { return refresh_rate_; }  // Вяртанне частаты абнаўлення экрана.
    void set_refresh_rate(int value);                   // Заданне і праверка частаты абнаўлення.

    int category_id() const override;                                   // Вяртанне кода катэгорыі манітора.
    std::string category_name() const override { return "Monitor"; }    // Вяртанне назвы катэгорыі манітора.
    std::vector<std::string> field_names() const override;              // Спіс назваў палёў манітора.
    void set_field(int field_no, const std::string& value) override;    // Заданне поля манітора па нумары.
    void serialize(std::ostream& os) const override;                    // Серыялізацыя манітора ў паток CSV.
    void deserialize(std::istream& is) override;                        // Дэсерыялізацыя манітора з патоку CSV.
    void print_header(std::ostream& os) const override;                 // Вывад загалоўка табліцы для манітора.
    void print_row(std::ostream& os) const override;                    // Вывад радка табліцы з данымі манітора.
    std::unique_ptr<Component> clone() const override;                  // Стварэнне паліморфнай копіі манітора.
};
