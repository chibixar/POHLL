#pragma once
#include "Component.h"
#include "VectorContainer.h"
#include <memory>
#include <string>

using Items = VectorContainer<std::unique_ptr<Component>>;  // Кантэйнер паліморфных указальнікаў на тавары.

class Command                                       // Абстрактны інтэрфейс каманды з падтрымкай адмены.
{
public:
    virtual ~Command() = default;                   // Віртуальны дэструктар інтэрфейсу.
    virtual void execute() = 0;                     // Выкананне аперацыі каманды.
    virtual void undo() = 0;                        // Адмена выкананай аперацыі.
    virtual std::string description() const = 0;    // Тэкставае апісанне дзеяння для часопіса.
};

class AddCommand : public Command       // Каманда дадання новага тавару ў каталог.
{
    Items& items_;                      // Спасылка на кантэйнер тавараў каталога.
    std::unique_ptr<Component> item_;   // Тавар для дадання або вяртання пры адмене.
    std::string article_;               // Артыкул тавару для запісу ў часопіс.

public:
    AddCommand(Items& items, std::unique_ptr<Component> item)   // Ініцыялізацыя каманды дадання тавару.
        : items_(items), item_(std::move(item)), article_(item_->article()) {}

    void execute() override { items_.push_back(std::move(item_)); }                     // Перанос тавару ў канец каталога.
    void undo() override    { item_ = items_.erase(items_.size() - 1); }                // Выдаленне апошняга дададзенага тавару.
    std::string description() const override { return "Add Item [" + article_ + "]"; }  // Фарміраванне апісання дадання.
};

class RemoveCommand : public Command        // Каманда выдалення тавару з захаваннем пазіцыі.
{
    Items& items_;                          // Спасылка на кантэйнер тавараў каталога.
    size_t index_;                          // Індэкс выдаляемага тавару ў каталогу.
    std::string article_;                   // Артыкул тавару для запісу ў часопіс.
    std::unique_ptr<Component> removed_;    // Захаваны выдалены тавар для адмены.

public:
    RemoveCommand(Items& items, size_t index)   // Ініцыялізацыя каманды выдалення па індэксе.
        : items_(items), index_(index), article_(items[index]->article()) {}

    void execute() override { removed_ = items_.erase(index_); }                            // Выдаленне тавару з захаваннем указальніка.
    void undo() override    { items_.insert(index_, std::move(removed_)); }                 // Вяртанне тавару на зыходную пазіцыю.
    std::string description() const override { return "Remove Item [" + article_ + "]"; }   // Фарміраванне апісання выдалення.
};

class EditCommand : public Command      // Каманда рэдагавання поля з рэзервовай копіяй.
{
    Items& items_;                      // Спасылка на кантэйнер тавараў каталога.
    size_t index_;                      // Індэкс рэдагуемага тавару.
    int field_;                         // Нумар змяняемага поля тавару.
    std::string value_;                 // Новае значэнне поля.
    std::string article_;               // Артыкул тавару для запісу ў часопіс.
    std::unique_ptr<Component> old_;    // Рэзервовая копія папярэдняга стану тавару.

public:
    EditCommand(Items& items, size_t index, int field, std::string value)   // Ініцыялізацыя каманды рэдагавання поля.
        : items_(items), index_(index), field_(field), value_(std::move(value)),
          article_(items[index]->article()) {}

    void execute() override                                                                 // Захаванне копіі і прымяненне новага значэння.
    {
        auto backup = items_[index_]->clone();                                              // Кланіраванне стану да змены поля.
        items_[index_]->set_field(field_, value_);                                          // Валідацыя і запіс новага значэння.
        old_ = std::move(backup);                                                           // Фіксацыя копіі пасля паспяховай валідацыі.
    }
    void undo() override { items_[index_] = std::move(old_); }                              // Аднаўленне папярэдняга стану тавару.
    std::string description() const override { return "Edit Item [" + article_ + "]"; }     // Фарміраванне апісання рэдагавання.
};
