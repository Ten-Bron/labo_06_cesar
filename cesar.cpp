//
// Created by lordelbardooo on 12/2/26.
//

#include "cesar.h"
#include <fstream>
#include <cstring>
#include <exception>
#include <iostream>

unsigned int cesar::modulo(const int n, const int m) const{
    // basic positive modulo formula since cpp doesn't apply modulos on signed numbers by default.
    return (((n)%m)+m)%m;
}

void cesar::write_message(const std::string& target_file_path) const {
    std::ofstream target_file(target_file_path);
    for (char c : initial_message){
        target_file << c;
        std::cout << "aaa";
    }
    target_file.close();
}


void cesar::code(const std::string& source_file_path, const std::string& target_file_path, const int key) const {
    // opening the clair file.
    if (!encode_key || encode_key >=27) {
        throw std::runtime_error("Error encoding key is 0 ! ");
    }
    std::ifstream source_file(source_file_path);
    if (!source_file) {
        throw std::runtime_error("Error while opening original file during encoding.");
    }
    // opening the chiffre file.
    std::ofstream target_file(target_file_path);
    if (!target_file) {
        throw std::runtime_error("Error while target file during encoding.");
    }
    char c;
    while (source_file.get(c)) {
        // check if the character is a letter.
        if (isalpha(c)) {
            // set up offset: 0->27 into 65->(...) or 97->(...).
            const unsigned short offset = islower(c)?LOW_RANGE_LOWERCASE:LOW_RANGE_CAPITAL;
            c =static_cast<char>(offset+modulo(c-offset+key, NUMBER_OF_LETTER));;
        }
        // writing target file.
        target_file << c;
    }
    // clean closure.
    source_file.close();
    target_file.close();
}
void cesar::encode(const std::string& source_file_path,const std::string& target_file_path) const {
    if (!does_file_exist(source_file_path)) {

        write_message(source_file_path);
    }
    code(source_file_path,target_file_path, encode_key);
}

void cesar::decode(const std::string& source_file_path, const std::string& target_file_path) const{
    code(source_file_path,target_file_path, -encode_key);
}
bool cesar::does_file_exist(const std::string& file_path) const{
    std::ifstream source_file(file_path);
    return source_file.good();
}