#include <iostream>
#include <fstream>
#include "../hpp/menu.hpp"
#include "../hpp/config.hpp"
#include "../hpp/bibliotheque.hpp"

int main() {
    Bibliotheque b;
    Config c;
    chargerConfig(c);
    chargerBibliotheque(b);
    menuPrincipal(b,c);
    return 0;
}