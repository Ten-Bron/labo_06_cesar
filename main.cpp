#include <iostream>
#include <string>
#include "cesar.h"
#include <exception>
#include <string>
int main() {
    const int key = 3;
    cesar message(key);
    const std::string clair_file = "clair";
    const std::string chiffre_file = "chiffre";
    const std::string dechiffre_file = "dechiffre";
    try {
        //message.write_message(clair_file, "THIS is a custom FILE, 123 XYZ ABC xyz abc !!");
        //message.reset(clair_file); // init the clair file with the initial text.
        message.encode(clair_file,chiffre_file);
        message.decode(chiffre_file,dechiffre_file);

        // This prints the files contents.
        message.print_file_contents(clair_file);
        message.print_file_contents(chiffre_file);
        message.print_file_contents(dechiffre_file);
    }
    // error manager
    catch (const std::runtime_error& e) {
        std::cerr << "ERROR : "<< e.what() << std::endl;
    }
    catch (const std::invalid_argument e) {
        std::cerr << "Cle nulle : " << e.what() << std::endl;
    }
    return 0;
}