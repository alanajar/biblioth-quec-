#include <iostream>
#include <fstream>
#include "../hpp/menu.hpp"
#include "../hpp/bibliotheque.hpp"
#include "../hpp/export_html.hpp"
#include "../hpp/config.hpp"


void menuPrincipal(Bibliotheque &b, Config &c) {
    int x;
    do {
        cout << c.logo << endl;
        cout << "1. Consulter les références" << endl << " 2. Gérer les références" << endl << "3. Chercher une référence"<< endl <<"4. Export HTML"<< endl << endl << "5.Paramètres"<< endl <<"6. Quitter" << endl;
        cin >> x;
        if (x == 1) consulterLivres(b,c);
        else if (x == 2) menuGestion(b);
        else if (x == 3) menuRecherche(b);
        else if (x == 4) exporterHTML(b);
        else if (x == 5) menuParametres(b,c);
    } while (x!=6);

    if (b.modifiee) {
        cout << "Sauvegarder ? (o/n): ";
        char r;
        cin >> r;
        if (r=='o') sauvegarderBibliotheque(b);
    }
    sauvegarderConfig(c);
}