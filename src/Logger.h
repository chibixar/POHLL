#pragma once
#include <string>

class Logger                                        // Статычны клас журналіравання дзеянняў у файл.
{
public:
    static void set_file(const std::string& path);  // Заданне шляху да файла часопіса.
    static void set_role(const std::string& role);  // Заданне актыўнай ролі сесіі.
    static void log(const std::string& action);     // Запіс падзеі з адзнакай часу.
};
