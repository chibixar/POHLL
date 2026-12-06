#pragma once
#include <stdexcept>
#include <string>

// Базавы клас выключэнняў інфармацыйнай сістэмы склада.
struct InventoryException  : std::runtime_error { using std::runtime_error::runtime_error; };
// Выключэнне пры памылках праверкі фарматаў і дыяпазонаў даных.
struct ValidationException : InventoryException { using InventoryException::InventoryException; };
// Выключэнне пры памылках чытання, запісу або разбору файлаў.
struct FileException       : InventoryException { using InventoryException::InventoryException; };
// Выключэнне пры адсутнасці запытанага тавару або катэгорыі.
struct NotFoundException   : InventoryException { using InventoryException::InventoryException; };
