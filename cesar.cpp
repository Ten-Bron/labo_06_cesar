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

void cesar::write_message(const std::string& target_file_name, const std::string& message) const {
    // this method allows the user to write anything on a txt file.
    std::string target_file_path = make_path(target_file_name);
    std::ofstream target_file(target_file_path);
    for (char c : message){
        target_file << c;
    }
    target_file.close();
}

void cesar::reset(const std::string& target_file_path) const {
    // this method overrides the source file with the initial text.
    write_message(target_file_path, initial_message);
}

bool cesar::code(const std::string& source_file_path, const std::string& target_file_path, const int key) const {
    // opening the clair file.
    if (!encode_key || encode_key >=26) {
        // check if the key belongs to [1,25].
        throw std::invalid_argument("Aucun fichier de sortie produit.");
    }
    std::ifstream source_file(source_file_path);
    if (!source_file) {
        // theres an issue while opening the original file.
        std::cout << source_file_path;
        throw std::runtime_error("Impossible d'ouvrir le fichier source: " + source_file_path);
    }
    // opening the chiffre file.
    std::ofstream target_file(target_file_path);
    if (!target_file) {
        // there were an issue while opening the target file.
        throw std::runtime_error("Impossible d'ouvrir le fichier cible: " + target_file_path);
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
    // everything went well !
    return true;
}
void cesar::encode(const std::string& source_file_name,const std::string& target_file_name) const {
    // this method encodes the text of <source_file> into the <target_file>
    std::string source_file_path = make_path(source_file_name);
    std::string target_file_path = make_path(target_file_name);
    if (!does_file_exist(source_file_path)) {
        // if the file doesnt exist, creating a new one before encoding anything.
        std::cout << source_file_path <<" n'existe pas, creation du fichier "<< source_file_name<< "..."<< std::endl;
        write_message(source_file_name, initial_message);
    }
    if (code(source_file_path,target_file_path, encode_key)) {
        // if eveything went well, notify the user.
        print_status("chiffré", target_file_name);
    }
}

void cesar::decode(const std::string& source_file_name,const std::string& target_file_name) const{
    // this decodes the text of source_file into the target_file.
    std::string source_file_path = make_path(source_file_name);
    std::string target_file_path = make_path(target_file_name);
    if (code(source_file_path,target_file_path, -encode_key)) {
        // if everything went well, notify the user.
        print_status( "déchiffré", target_file_name);
    }
}
bool cesar::does_file_exist(const std::string& file_path) const{
    // return true if the file does exist, false otherwise.
    std::ifstream source_file(file_path);
    bool bDoes_exist = source_file.good();
    source_file.close();
    return bDoes_exist;
}
std::string cesar::make_path(const std::string& file_name)const {
    // this method converts file names into paths.
    return folder_path + file_name + file_format;
}

void cesar::print_file_contents(const std::string& file_name) {
    std::cout << "------------------------------" << std::endl;
    std::cout << "--DEBUT DE : [" << file_name << "] ---" << std::endl;
    std::string file_path = make_path(file_name);

    std::ifstream file(file_path);
    if (!file) {
        throw(std::runtime_error("Could not open file in print_file_contents."));
    }
    char c;
    while (file.get(c)) {
        std::cout << c;
    }
    std::cout << "\n--FIN DE : [" << file_name << "] ---" << std::endl;
}
void cesar::print_status(const std::string& message,const std::string& file) const {
    std::cout << "Texte "<<message<< " dans "<<folder_path<< file << file_format  << std::endl;
}