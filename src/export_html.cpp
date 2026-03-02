#include "../hpp/export_html.hpp"
#include "../hpp/bibliotheque.hpp"
#include <fstream>
#include <vector>
#include <algorithm>
#include <cctype>

// Helper : Nettoie le titre pour le tri (ignore les articles et met en minuscule)
std::string getTitrePourTri(std::string titre) {
    std::string s = "";
    for(char c : titre) s += tolower(c);
    
    // Liste des articles à ignorer
    std::vector<std::string> articles = {"le ", "la ", "l'", "un ", "une ", "les ", "des "};
    for(const std::string& art : articles) {
        if (s.compare(0, art.length(), art) == 0) {
            return s.substr(art.length());
        }
    }
    return s;
}

// Helper : Détermine la catégorie (Lettre ou #)
char getCategorie(const std::string& titre) {
    std::string clean = getTitrePourTri(titre);
    if (!clean.empty() && isalpha(clean[0])) return toupper(clean[0]);
    return '#';
}

void exporterHTML(const Bibliotheque &b) {
    std::ofstream f("bibliotheque.html");
    if (!f) return;

    // 1. Trier les livres
    std::vector<Livre> trie = b.livres;
    std::sort(trie.begin(), trie.end(), [](const Livre &a, const Livre &b) {
        return getTitrePourTri(a.titre) < getTitrePourTri(b.titre);
    });

    // 2. Déterminer les lettres présentes (pour les liens actifs)
    bool present[27] = {false}; // 0 = #, 1 = A, ..., 26 = Z
    for(const auto& l : trie) {
        char cat = getCategorie(l.titre);
        if (cat == '#') present[0] = true;
        else present[cat - 'A' + 1] = true;
    }

    // 3. Génération HTML
    f << "<html><head><meta charset='utf-8'><title>Bibliothèque</title></head><body>";
    f << "<h1>" << b.titre << "</h1>";

    // Index
    f << "<nav><ul>";
    if (present[0]) f << "<li><a href='#hash'>#</a></li>"; else f << "<li>#</li>";
    for(int i = 0; i < 26; i++) {
        char c = 'A' + i;
        if (present[i+1]) f << "<li><a href='#" << c << "'>" << c << "</a></li>";
        else f << "<li>" << c << "</li>";
    }
    f << "</ul></nav><hr>";

    // Corps
    for(int i = 0; i < 27; i++) {
        if (!present[i]) continue;
        char cat = (i == 0) ? '#' : ('A' + i - 1);
        f << "<h2 id='" << (i == 0 ? "hash" : std::string(1, cat)) << "'>" << cat << "</h2><ul>";
        
        for(const auto& l : trie) {
            if (getCategorie(l.titre) == cat) {
                f << "<li><b>" << l.titre << "</b> (" << l.date << ") - Auteur: ";
                for(const auto& aut : l.auteurs) f << aut << " ";
                f << "</li>";
            }
        }
        f << "</ul>";
    }

    f << "</body></html>";
    f.close();
}