#include "ComponentFactory.h"
#include "constants.h"
#include "exceptions.h"
#include "Internals.h"
#include "Peripherals.h"

std::unique_ptr<Component> ComponentFactory::create(int category_id)
{
    switch (category_id)                                                                                // Выбар канкрэтнага класа па коду катэгорыі.
    {
    case CAT_MOUSE:     return std::make_unique<Mouse>();                                               // Стварэнне аб'екта мышы.
    case CAT_KEYBOARD:  return std::make_unique<Keyboard>();                                            // Стварэнне аб'екта клавіятуры.
    case CAT_MONITOR:   return std::make_unique<Monitor>();                                             // Стварэнне аб'екта манітора.
    case CAT_PROCESSOR: return std::make_unique<Processor>();                                           // Стварэнне аб'екта працэсара.
    case CAT_RAM:       return std::make_unique<RAM>();                                                 // Стварэнне аб'екта модуля памяці.
    default: throw NotFoundException("Unknown product category ID: " + std::to_string(category_id));    // Выключэнне для невядомай катэгорыі.
    }
}
