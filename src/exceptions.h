#pragma once
#include <stdexcept>
#include <string>

struct InventoryException  : std::runtime_error { using std::runtime_error::runtime_error; };       // Базавы клас выключэнняў сістэмы склада.
struct ValidationException : InventoryException { using InventoryException::InventoryException; };  // Памылкі праверкі фарматаў і дыяпазонаў.
struct FileException       : InventoryException { using InventoryException::InventoryException; };  // Памылкі чытання, запісу і разбору файлаў.
struct NotFoundException   : InventoryException { using InventoryException::InventoryException; };  // Адсутнасць тавару або катэгорыі.
