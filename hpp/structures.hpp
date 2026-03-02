#ifndef STRUCTURES_HPP  
#define STRUCTURES_HPP
#include <string>
#include <vector>
using namespace std;
struct Livre {
    string isbn;
    string titre;
    string langue;
    vector<string> auteurs;
    string description;
    string date;
    string genre;
};
struct Bibliotheque {
    string titre;
    string description;
    vector<Livre> livres;
    bool modifiee;
};
struct Config {
    int nbr;
    string logo;
};
#endif