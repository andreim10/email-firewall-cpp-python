#pragma once

#include <string>
#include <regex>

class EmailFilter {
public:
    EmailFilter();

    // Returnează true dacă mesajul conține elemente suspecte
    bool isSuspicious(const std::string& message) const;

private:
    // Compilăm regex-urile o singură dată la inițializare pentru performanță
    std::regex url_pattern;
    std::regex sql_injection_pattern;
};