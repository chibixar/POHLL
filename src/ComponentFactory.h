#pragma once
#include "Component.h"
#include <memory>

class ComponentFactory                                          // Фабрыка паліморфнага стварэння камплектуючых.
{
public:
    static std::unique_ptr<Component> create(int category_id);  // Стварэнне аб'екта па ідэнтыфікатары катэгорыі.
};
