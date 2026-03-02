#include <iostream>
#include <fstream>
#include "../hpp/bibliotheque.hpp"

using namespace std;
bool isbnExiste(const Bibliotheque &b, const string &isbn) {
    for (const auto &l : b.livres) {
        if (l.isbn == isbn) return true;
    }
    return false;
}

void chargerBibliotheque(Bibliotheque &b) {
    ifstream f("fichier/library.db");
    if (!f) {                 // si le fichier n'existe pas on va demander l'utilisateur de remplir les donnée dans la structure du biblioteque
        cout << "Titre bibliothèque : ";
        getline(cin, b.titre);                
        cout << "Description (ligne vide pour terminer )" << endl ;
        string l;
        while (getline(cin,l) && !l.empty())
            b.description = b.description + l + "\n";
        b.modifiee = true;
        return;
    }
    getline(f, b.titre);
    getline(f, b.description);
    int n; // il n'est pas indiquer dans l'innoncer mais j'ai ajouter un nombre de livre
    string a; // pour l'auteur
    string dis,d="" ; // pour les ligne de discription 
    f >> n;
    for (int i=0;i<n;i++) {
        Livre l;
        getline(f,l.isbn);
        getline(f,l.titre);
        getline(f,l.langue);
        while (getline(f,a) && !a.empty()){
            l.auteurs.push_back(a);
        }
        while (getline(f,dis) && !dis.empty()){
            d=d+dis;
        }
        l.description = d ;
        getline(f,l.date);
        getline(f,l.genre);
        b.livres.push_back(l);
    }
    b.modifiee = false;
}

void sauvegarderBibliotheque( Bibliotheque &b) {
    ofstream f("fichier/library.db");
    if (!f) return; // Sécurité
    f << b.titre << endl;
    f << b.description << endl;
    f << b.livres.size() << endl;

    for (const Livre &l : b.livres) { // Utilise const & pour la lecture
        f << l.isbn << endl;
        f << l.titre << endl;
        f << l.langue << endl;
        f << l.auteurs.size() << endl;
        for (const string &ch : l.auteurs) f << ch << endl;
        f << endl;
        f << l.description << endl;
        f << endl;
        f << l.date << endl;
        f << l.genre << endl;
    }
}

void ajouterLivre(Bibliotheque &b) {
    Livre l;
    do {
        cout << "ISBN (13 chiffres) : ";
        getline(cin, l.isbn);
        if (isbnExiste(b, l.isbn)) cout << "ISBN déjà présent !" << endl;
    } while (isbnExiste(b, l.isbn));
    cout << "ISBN : ";
    getline(cin,l.isbn);
    cout << "Titre : ";
    getline(cin,l.titre);
    cout << "Langue : ";
    getline(cin,l.langue);
    cout << "Auteurs (ligne vide pour finir)" << endl;
    string a;
    while (getline(cin,a) && !a.empty())
        l.auteurs.push_back(a);

    cout << "Description (ligne vide):\n";
    while (getline(cin,a) && !a.empty()){
        l.description =l.description  + a + "\n";}
    do {
        cout << "Date : ";
        getline(cin,l.date);
    } while (!dateValide(l.date));

    cout << "Genre : ";
    getline(cin,l.genre);
    b.livres.push_back(l);
    b.modifiee = true;
}
void menuGestion(Bibliotheque &b) {
    int x;
    do {
        cout << "\n--- Gérer les références ---\n";
        cout << "1. Ajouter une référence\n";
        cout << "2. Importer des références (CSV)\n";
        cout << "3. Supprimer toutes les références\n";
        cout << "4. Retour\n";
        cout << "x : ";
        cin >> x;
        if (x == 1) ajouterLivre(b);
        else if (x == 2) importerCSV(b);
        else if (x == 3) supprimerTous(b);

    } while (x != 4);
}

void consulterLivres( Bibliotheque &b,  Config &c) {
    int page = 0;
    while (true) {
        system("cls");
        int start = page * c.nbr;
        for (int i=0;i<c.nbr;i++) {
            int idx = start+i;
            if (idx >= (int)b.livres.size()) 
            {break;}
            cout << idx+1 << ". " << b.livres[idx].titre
                 << " (" << b.livres[idx].isbn << ") " << endl;
        }
        cout << "\n[n] suivante [p] précédente [q] quitter [0-9] voir détail : ";
        string entree;
        cin >> entree;

        if (entree == "n") page++;
        else if (entree == "p" && page > 0) page--;
        else if (entree == "q") break;
        else {
            try {
                int choix = stoi(entree) - 1; // Convertit le texte en nombre
                if (choix >= start && choix < (int)b.livres.size()) {
                    afficherDetailsLivre(b.livres[choix]);
                    cout << "Appuyez sur Entrée pour revenir...";
                    cin.ignore(); cin.get(); // Pause
                    }
                } catch (...) { cout << "Entrée invalide." << endl; }
            }
    }
}
void afficherDetailsLivre(const Livre &l) {
    cout << "\n--- Détails du livre ---\n";
    cout << "Titre : " << l.titre << "\nISBN : " << l.isbn 
         << "\nLangue : " << l.langue << "\nDate : " << l.date 
         << "\nGenre : " << l.genre << endl;
    cout << "Auteurs : ";
    for (const auto &a : l.auteurs) cout << a << ", ";
    cout << "\nDescription : " << l.description << endl;
}
void menuRecherche( Bibliotheque &b) {
    int x;
    do {
        cout << "\n--- Chercher une référence ---\n";
        cout << "1. Par ISBN-13\n";
        cout << "2. Par numéro d'éditeur\n";
        cout << "3. Par titre\n";
        cout << "4. Retour\n";
        cout << "x : ";
        cin >> x;
        if (x == 1) {
            string isbn;
            cout << "donner ISBN : ";
            getline(cin, isbn);
            for (Livre &l : b.livres)
                if (l.isbn == isbn)
                    cout << l.titre << endl;
        }else if (x == 2) {
            string ed;
            cout << "donner le Code éditeur : ";
            getline(cin, ed);
            for (Livre &l : b.livres)
                if (l.isbn.find("-" + ed + "-") != string::npos)
                    cout << l.titre << endl;
        }else if (x == 3) {
            string t;
            cout << "Rechercher par titre: ";
            getline(cin, t);
            t = Minuscules(t);
            for (Livre &l : b.livres)
                if (Minuscules(l.titre).find(t) != string::npos)
                    cout << l.titre << endl;
        }

    } while (x != 4);
}
void rechercherLivre( Bibliotheque &b) {
    cout << "Titre à chercher : ";
    string t;
    getline(cin,t);
    for (Livre &l : b.livres)
        if (Minuscules(l.titre) == t ){
            break;
        }else{
            cout << l.titre << " - " << l.isbn << endl;
        }
}

void supprimerTous(Bibliotheque &b) {
    cout << "Confirmer suppression (o/n): ";
    char c;
    cin >> c;
    if (c=='o') {
        b.livres.clear();
        b.modifiee = true;
    }
}
void importerCSV(Bibliotheque &b) {
    string path;
    cout << "donner le path pour le fichier CSV : ";
    getline(cin, path);
    path = "C:\\education\\vie professionel\\s1.01 bu\\projet\\src\\test.csv";
    ifstream f(path);
    if (!f) {
        cout << "impossible d'ouvrir le fichier" << endl;
        return;
    }
    string ligne;
    getline(f, ligne); // ignorer la premier ligne
    vector<string> champs;
    string champ;
    bool dansGuillemets = false;
    char c;

    while (f.get(c)) {

        if (c == '"') {
            dansGuillemets = !dansGuillemets;
        }
        else if (c == ';' && !dansGuillemets) {
            champs.push_back(champ);
            champ.clear();
        }
        else if (c == '\n' && !dansGuillemets) {
            champs.push_back(champ);
            champ.clear();
            if (champs.size() == 7) {
                Livre l;
                l.isbn   = champs[0];
                l.titre  = champs[1];
                l.langue = champs[2];
                vector<string> aut = decouper(champs[3], ',');
                for (string &a : aut)
                    l.auteurs.push_back(a);
                l.date = champs[4];
                l.description = champs[5]; // résumé multilignes
                l.genre = champs[6];
                b.livres.push_back(l);
            }

            champs.clear();
        }
        else {
            champ += c;
        }
    }

    b.modifiee = true;
    cout << "Import CSV terminé avec succès.\n";
}
string Minuscules( string& str) {
    string res;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            res += str[i] + 32; // Convertir en minuscule code ASci
        } else {
            res += str[i];
        }
    }
    return res;
}
vector<string> decouper( string &s, char ch) {
    vector<string> res;
    string tmp;
    for (char c : s) {
        if (c == ch) {
            res.push_back(tmp);
            tmp.clear();
        } else tmp = tmp + c;
    }
    res.push_back(tmp);
    return res;
}
bool dateValide( string &d) {
    if (d.size() != 10) return false;
    if (d[2] != '/' || d[5] != '/') return false;
    int j = stoi(d.substr(0,2));
    int m = stoi(d.substr(3,2));
    int a = stoi(d.substr(6,4));
    return j>=1 && j<=31 && m>=1 && m<=12 && a>=1000;
}