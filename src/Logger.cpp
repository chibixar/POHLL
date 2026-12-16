#include "Logger.h"
#include <ctime>
#include <fstream>
#include <iomanip>

namespace
{
std::string g_path = "logs.txt";    // Шлях да файла часопіса па змаўчанні.
std::string g_role = "System";      // Актыўная роля карыстальніка для запісаў.
}

void Logger::set_file(const std::string& path) { g_path = path; }   // Абнаўленне шляху да файла часопіса.
void Logger::set_role(const std::string& role) { g_role = role; }   // Абнаўленне ролі бягучай сесіі.

void Logger::log(const std::string& action)
{
    std::ofstream out(g_path, std::ios::app);   // Адкрыццё часопіса ў рэжыме дазапісу.
    if (!out)
        return;                                 // Ігнараванне памылкі адкрыцця файла часопіса.

    if (out.tellp() == 0)   // Запіс загалоўка толькі ў новы пусты файл.
        out << "# Date       Time     | Role           | Action\n"
               "#-------------------+----------------+---------------------------------\n";

    std::time_t now = std::time(nullptr);       // Атрыманне бягучага сістэмнага часу.
    std::tm tm{};                               // Структура для лакальнага часу.
#ifdef _WIN32
    localtime_s(&tm, &now);                     // Пераўтварэнне часу ў лакальны для Windows.
#else
    localtime_r(&now, &tm);                     // Пераўтварэнне часу ў лакальны для POSIX.
#endif
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << " | " << std::left << std::setw(14)
        << g_role << " | " << action << '\n';   // Фарматаваны запіс радка падзеі.
}
