#include "email_filter.hpp"
#include <iostream>

EmailFilter::EmailFilter() {
    // Regex simplu pentru URL-uri (detectează http:// sau https:// urmat de caractere)
    url_pattern = std::regex(R"(https?://[^\s]+)", std::regex_constants::ECMAScript | std::regex_constants::optimize);

    // Regex pentru SQLi: caută potriviri de tipul ' OR '1'='1 sau instrucțiuni UNION/SELECT
    sql_injection_pattern = std::regex(R"(('\s*or\s*[^=]+=\s*[^=]+)|(UNION\s+SELECT)|(SELECT\s+.*\s+FROM))", 
                                       std::regex_constants::ECMAScript | std::regex_constants::icase | std::regex_constants::optimize);
}

bool EmailFilter::isSuspicious(const std::string& message) const {
    // std::regex_search returnează true dacă găsește un match oriunde în text
    if (std::regex_search(message, url_pattern)) {
        std::cout << "[BLOCKED] Detectat URL suspect.\n";
        return true;
    }
    
    if (std::regex_search(message, sql_injection_pattern)) {
        std::cout << "[BLOCKED] Detectată tentativă de SQL Injection.\n";
        return true;
    }

    return false;
}