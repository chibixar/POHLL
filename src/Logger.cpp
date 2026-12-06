#include "Logger.h"
#include <ctime>
#include <fstream>
#include <iomanip>

namespace
{
// Бягучыя налады шляху да файла часопіса і ролі карыстальніка.
std::string g_path = "logs.txt";
std::string g_role = "System";
}

void Logger::set_file(const std::string& path) { g_path = path; }
void Logger::set_role(const std::string& role) { g_role = role; }

// Дазапіс радка з бягучай датай, часам, роляй і апісаннем падзеі ў канец файла.
void Logger::log(const std::string& action)
{
    std::ofstream out(g_path, std::ios::app);
    if (!out)
        return;

    std::time_t now = std::time(nullptr);
    std::tm tm{};
    // Атрыманне лакальнага часу ў залежнасці ад мэтавай аперацыйнай сістэмы.
#ifdef _WIN32
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << " | " << std::left << std::setw(14)
        << g_role << " | " << action << '\n';
}
