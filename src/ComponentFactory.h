#pragma once
#include "Component.h"
#include <memory>

// Фабрыка паліморфнага стварэння аб'ектаў камплектуючых па коду катэгорыі.
class ComponentFactory
{
public:
    static std::unique_ptr<Component> create(int category_id);
};
