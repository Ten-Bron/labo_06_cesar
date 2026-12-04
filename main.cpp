#include <iostream>
#include <string>
#include "cesar.h"
#include <exception>
#include "affichage.h"
#include <string>
int main() {
    cesar message(1);
    const std::string clair_file = "../fichiers_txt/clair.txt";
    const std::string chiffre_file = "../fichiers_txt/chiffre.txt";
    const std::string dechiffre_file = "../fichiers_txt/dechiffre.txt";
    try {
        message.encode(clair_file,chiffre_file);
        message.decode(chiffre_file,dechiffre_file);

        print_file_contents(clair_file);
        print_file_contents(chiffre_file);
        print_file_contents(dechiffre_file);

    }
    // 
    catch (const std::runtime_error& e) {
        std::cerr << "ERROR : "<< e.what() << std::endl;
    }
    return 0;
}