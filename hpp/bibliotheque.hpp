#ifndef BIBLIOTHEQUE_HPP  
#define BIBLIOTHEQUE_HPP
#include "../hpp/structures.hpp"
void chargerBibliotheque(Bibliotheque &b);
void sauvegarderBibliotheque( Bibliotheque &b);
void ajouterLivre(Bibliotheque &b);
void menuGestion(Bibliotheque &b);
void importerCSV(Bibliotheque &b);
void consulterLivres( Bibliotheque &b,  Config &c);
void rechercherLivre( Bibliotheque &b);
void supprimerTous(Bibliotheque &b);
void menuRecherche( Bibliotheque &b);
void afficherDetailsLivre(const Livre &l);
vector<string> decouper( string &s, char ch);
bool dateValide( string &d);
string Minuscules( string& str);
#endif