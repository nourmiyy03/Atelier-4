#include <iostream>
#include <vector>
#include <string>
using namespace std;

// CLASSE CLIENT 
class Client {
private:
    string nom;
    string CIN;
    int idClient;

public:
    Client(string nom, string CIN, int id)
        : nom(nom), CIN(CIN), idClient(id) {}

    void afficherInfos() const {
        cout << "Client: " << nom << " | CIN: " << CIN << " | ID: " << idClient << endl;
    }

    string getNom() const { return nom; }
    string getCIN() const { return CIN; }
    int getId() const { return idClient; }
};

// CLASSE COMPTE BANCAIRE
class AgentBancaire;  // declaration anticipee
class Banque;         // declaration anticipee

class CompteBancaire {
private:
    int numeroCompte;
    double solde;
    string codeSecret;
    Client* proprietaire;

public:
    CompteBancaire(int num, double soldeInit, string code, Client* c)
        : numeroCompte(num), solde(soldeInit), codeSecret(code), proprietaire(c) {}

    void deposer(double montant) {
        solde += montant;
    }

    bool retirer(double montant) {
        if (montant > solde) {
            cout << "Fonds insuffisants pour le compte #" << numeroCompte << endl;
            return false;
        }
        solde -= montant;
        return true;
    }

    void afficherPublic() const {
        cout << "Compte #" << numeroCompte
             << " | Proprietaire: " << proprietaire->getNom()
             << " | Solde: " << solde << " DH" << endl;
    }

private:
    friend class AgentBancaire;
    friend class Banque;
};

//  CLASSE AGENT BANCAIRE 
class AgentBancaire {
private:
    string nom;
    int idAgent;

public:
    AgentBancaire(string nom, int id)
        : nom(nom), idAgent(id) {}

    void consulterCodeSecret(const CompteBancaire& c) const {
        cout << "[Agent " << nom << "] Code secret du compte #"
             << c.numeroCompte << " : " << c.codeSecret << endl;
    }

    void transfert(CompteBancaire& source, CompteBancaire& destination, double montant) const {
        cout << "[Agent " << nom << "] Transfert de " << montant << " DH de "
             << source.proprietaire->getNom() << " vers " << destination.proprietaire->getNom() << endl;

        if (source.retirer(montant)) {
            destination.deposer(montant);
            cout << "✅ Transfert reussi." << endl;
        } else {
            cout << "❌ echec du transfert : solde insuffisant." << endl;
        }
    }

    void afficherInfos() const {
        cout << "Agent Bancaire: " << nom << " | ID: " << idAgent << endl;
    }
};

//  CLASSE BANQUE 
class Banque {
private:
    vector<Client*> clients;
    vector<CompteBancaire*> comptes;
    vector<AgentBancaire*> agents;

public:
    void ajouterClient(Client* c) { clients.push_back(c); }
    void ajouterCompte(CompteBancaire* c) { comptes.push_back(c); }
    void ajouterAgent(AgentBancaire* a) { agents.push_back(a); }

    void afficherComptes() const {
        cout << "\n=== Liste des comptes ===" << endl;
        for (auto c : comptes) {
            c->afficherPublic();
        }
    }

    void rapportAudit() const {
        cout << "\n=== RAPPORT D'AUDIT INTERNE ===" << endl;
        for (auto c : comptes) {
            cout << "Compte #" << c->numeroCompte
                 << " | Client: " << c->proprietaire->getNom()
                 << " | CIN: " << c->proprietaire->getCIN()
                 << " | Solde: " << c->solde
                 << " | Code secret: " << c->codeSecret
                 << endl;
        }
    }
};

int main() {
    // Creation des clients
    Client c1("Ahmed", "AB123456", 1);
    Client c2("Fatima", "CD789012", 2);

    // Creation des comptes
    CompteBancaire compte1(1001, 5000.0, "1234", &c1);
    CompteBancaire compte2(1002, 3000.0, "9999", &c2);

    // Creation d'un agent et de la banque
    AgentBancaire agent1("Youssef", 101);
    Banque banque;

    // Ajout dans la banque
    banque.ajouterClient(&c1);
    banque.ajouterClient(&c2);
    banque.ajouterCompte(&compte1);
    banque.ajouterCompte(&compte2);
    banque.ajouterAgent(&agent1);

    // Simulation d'operations
    compte1.deposer(2000);
    compte2.retirer(500);

    // Transfert via agent
    agent1.transfert(compte1, compte2, 1500);

    // Consultation confidentielle
    agent1.consulterCodeSecret(compte1);

    // Audit interne
    banque.afficherComptes();
    banque.rapportAudit();

    return 0;
}
