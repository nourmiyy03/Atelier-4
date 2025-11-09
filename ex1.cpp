#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Classe de base 
class Ressource {
protected:
    int id;
    string titre;
    string auteur;
    int annee;

public:
    Ressource(int id, string titre, string auteur, int annee)
        : id(id), titre(titre), auteur(auteur), annee(annee) {}

    virtual ~Ressource() {}

    // Methodes virtuelles pour être redefinies
    virtual void afficherInfos() const {
        cout << "ID: " << id << ", Titre: " << titre
             << ", Auteur: " << auteur << ", Annee: " << annee << endl;
    }

    virtual void telecharger() const {
        cout << "Telechargement de la ressource generique..." << endl;
    }

    int getId() const { return id; }
    string getTitre() const { return titre; }
    string getAuteur() const { return auteur; }
    int getAnnee() const { return annee; }

    // Surcharge de l’operateur ==
    bool operator==(const Ressource &r) const {
        return this->id == r.id;
    }
};

//Classe Telechargeable 
class Telechargeable {
public:
    virtual void telecharger() const {
        cout << "Telechargement en cours depuis Telechargeable..." << endl;
    }

    void afficherMessage() const {
        cout << "Ressource disponible au telechargement." << endl;
    }

    virtual ~Telechargeable() {}
};

//Classes derivees 
class Livre : public Ressource, public Telechargeable {
private:
    int nbPages;

public:
    Livre(int id, string titre, string auteur, int annee, int nbPages)
        : Ressource(id, titre, auteur, annee), nbPages(nbPages) {}

    void afficherInfos() const override {
        cout << "[Livre] ";
        Ressource::afficherInfos();
        cout << "Nombre de pages: " << nbPages << endl;
    }

     void telecharger() const override {
        Telechargeable::afficherMessage();
        cout << "Telechargement du livre \"" << titre << "\" en format PDF..." << endl;
    }
    using Telechargeable::afficherMessage;

};

class Magazine : public Ressource, public Telechargeable {
private:
    int numero;

public:
    Magazine(int id, string titre, string auteur, int annee, int numero)
        : Ressource(id, titre, auteur, annee), numero(numero) {}

    void afficherInfos() const override {
        cout << "[Magazine] ";
        Ressource::afficherInfos();
        cout << "Numero: " << numero << endl;
    }

    void telecharger() const override {
        cout << "Telechargement du magazine \"" << titre << "\" en format numerique..." << endl;
    }
};

class Video : public Ressource, public Telechargeable {
private:
    int duree; // en minutes

public:
    Video(int id, string titre, string auteur, int annee, int duree)
        : Ressource(id, titre, auteur, annee), duree(duree) {}

    void afficherInfos() const override {
        cout << "[Video] ";
        Ressource::afficherInfos();
        cout << "Duree: " << duree << " minutes" << endl;
    }

    void telecharger() const override {
        cout << "Telechargement de la video \"" << titre << "\" en format MP4..." << endl;
    }
};

// Classe Mediatheque 
class Mediatheque {
private:
    vector<Ressource*> ressources;

public:
    void ajouter(Ressource* r) {
        ressources.push_back(r);
    }

    void afficher() const {
        cout << "\n--- Contenu de la mediatheque ---\n";
        for (const auto& r : ressources) {
            r->afficherInfos();
            cout << "-----------------------------\n";
        }
    }

    // Surcharges de la methode rechercher()
    void rechercher(string titre) const {
        cout << "\nRecherche par titre: " << titre << endl;
        for (const auto& r : ressources) {
            if (r->getTitre() == titre)
                r->afficherInfos();
        }
    }

    void rechercher(int annee) const {
        cout << "\nRecherche par annee: " << annee << endl;
        for (const auto& r : ressources) {
            if (r->getAnnee() == annee)
                r->afficherInfos();
        }
    }

    void rechercher(string auteur, int annee) const {
        cout << "\nRecherche par auteur + annee: " << auteur << ", " << annee << endl;
        for (const auto& r : ressources) {
            if (r->getAuteur() == auteur && r->getAnnee() == annee)
                r->afficherInfos();
        }
    }
};

int main() {
    // Creation d'objets
    Livre l1(1, "Les Miserables", "Victor Hugo", 1862, 1488);
    Magazine m1(2, "Science & Vie", "Collectif", 2024, 305);
    Video v1(3, "Le Monde Quantique", "Arte", 2022, 60);

    // Affichage et telechargement
    l1.afficherInfos();
    l1.telecharger();
    l1.afficherMessage();

    cout << endl;
    m1.afficherInfos();
    m1.telecharger();

    cout << endl;
    v1.afficherInfos();
    v1.telecharger();

    // Comparaison
    Livre l2(1, "Les Miserables", "Victor Hugo", 1862, 1488);
    cout << "\nComparaison l1 et l2 : ";
    cout << ((l1 == l2) ? "Identiques" : "Differents") << endl;

    // Creation mediatheque
    Mediatheque med;
    med.ajouter(&l1);
    med.ajouter(&m1);
    med.ajouter(&v1);

    // Affichage et recherche
    med.afficher();
    med.rechercher("Les Miserables");
    med.rechercher(2022);
    med.rechercher("Victor Hugo", 1862);

    return 0;
}
