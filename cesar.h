//
// Created by lordelbardooo on 12/2/26.
//
#include <string>
#include <fstream>

#ifndef INC_06_CESAR_CHIFFREMENT_H
#define INC_06_CESAR_CHIFFREMENT_H


struct cesar {
    enum {
        LOW_RANGE_LOWERCASE = 97,
        LOW_RANGE_CAPITAL = 65,
        NUMBER_OF_LETTER = 26
    };
    const unsigned short encode_key;
    std::string initial_message = "Bonjour, le monde !\n "
                                  "Le chat dort.\n "
                                  "\n"
                                  "XYZ xyz 123.";

    bool does_file_exist(const std::string& file_path) const;
    void write_message(const std::string& target_file_path) const;
    cesar(const short int key =0):encode_key(key) {};
    void code(const std::string& source_file_path, const std::string& target_file_path, const int) const;
    void encode(const std::string& source_file_path, const std::string& target_file_path) const;
    void decode(const std::string& source_file_path, const std::string& target_file_path) const;
    unsigned int modulo(const int n, const int m)const;
};
#endif //INC_06_CESAR_CHIFFREMENT_H
