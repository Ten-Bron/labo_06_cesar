//
// Created by lordelbardooo on 12/3/26.
//

#include "affichage.h"
#include <fstream>
#include <string>
#include <exception>
#include <iostream>

void print_file_contents(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file) {
        throw(std::runtime_error("Could not open file in print_file_contents."));
    }
    char c;
    std::cout << "\n--- DEBUT DU MESSAGE" << "---" << std::endl;
    while (file.get(c)) {
        std::cout << c;
    }
    std::cout <<std::endl<< "--- FIN DU MESSAGE" << "---" << std::endl;
}
