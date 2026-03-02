#include <fstream>
#include <iostream>
#include "../hpp/config.hpp"

void chargerConfig(Config &c) {
    ifstream f("fichier/app.conf");
    if (!f) {
c.logo = "\n";
c.logo += "  --------------------------------------------------\n";
c.logo += "  |  ____  _ _ _             _   _            _   |\n";
c.logo += "  | | __ )(_) | |__   ___  | |_| |__   ___  | |  |\n";
c.logo += "  | |  _ \\| | | '_ \\ / _ \\ | __| '_ \\ / _ \\ | |  |\n";
c.logo += "  | | |_) | | | |_) |  __/ | |_| | | |  __/ |_|  |\n";
c.logo += "  | |____/|_|_|_.__/ \\___|  \\__|_| |_|\\___| (_)  |\n";
c.logo += "  --------------------------------------------------\n";
c.logo += "        Livres, Lectures et Découvertes \n\n";
        return;
    }
    f >> c.nbr;
    string lo ;
    while (getline(f,lo) && !lo.empty()){
        c.logo =c.logo + lo + "\n";}
}

void sauvegarderConfig(const Config &c) {
    ofstream f("fichier/app.conf");
    f << c.logo << endl;
    f << c.nbr << endl;
}
void menuParametres(Bibliotheque &b, Config &c) {
    int x;
    do {
        cout << "\n--- Paramètres ---\n";
        cout << "1. Modifier titre et description\n";
        cout << "2. Paramétrer l'affichage \n";
        cout << "3. Modifier le logo\n";
        cout << "4. Quitter\n";
        cout << "x : ";
        cin >> x;
        if (x == 1) {
            string s;
            cout << "Nouveau titre" << endl ;
            getline(cin, s);
            if (!s.empty()) {b.titre = s;}
            cout << "Nouvelle description laisser vide pour le conserver" << endl;
            string l;
            string ll;
            while (getline(cin,l) && !l.empty())
                ll = ll+ l + "\n";
            if (!ll.empty()) {b.description = ll;}
            b.modifiee = true;
        }
        else if (x == 2) {
            cout << "Nouveau nombre par page : ";
            int n;
            cin >> n;
            if (n > 0) c.nbr = n;
        }

        else if (x == 3) {
            cout << "Nouveau logo (fin ligne vide):\n";
            string l,logo;
            while (getline(cin,l) && !l.empty())
                logo += l + "\n";
            if (!logo.empty()) {c.logo = logo;}
        }

    } while (x != 4);
}