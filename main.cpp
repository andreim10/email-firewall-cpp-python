// main.cpp
#include "email_filter.hpp"
#include "socket_client.hpp"
#include <iostream>
#include <fstream>
#include <string>

int main() {
    EmailFilter filter;
    
    // Inițializăm clientul pe IP-ul local (localhost) și portul 8080
    SocketClient client("127.0.0.1", 8080);
    
    // Încercăm conectarea. Momentan va eșua pentru că nu am scris serverul de Python,
    // dar e important să avem logica pregătită!
    bool is_connected = client.connectToServer();

    std::string filename = "mesaje.txt";
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "[EROARE] Nu s-a putut deschide fisierul: " << filename << "\n";
        return 1;
    }

    std::cout << "\n--- Pornire Firewall C++ cu Suport Retea ---\n\n";

    std::string line;
    int line_count = 1;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::cout << "Mesaj #" << line_count++ << ": \"" << line << "\"\n";
        
        if (filter.isSuspicious(line)) {
            std::cout << "Status: RESPINS local de Regex (C++)\n";
        } else {
            std::cout << "Status: ACCEPTAT local. ";
            if (is_connected) {
                std::cout << "Se trimite catre analiza NLP (Python)...\n";
                client.sendMessage(line);
            } else {
                std::cout << "[OFFLINE] Nu s-a putut trimite (Serverul Python nu e pornit).\n";
            }
        }
        std::cout << "--------------------------------------\n";
    }

    file.close();
    return 0;
}