// exercice 1 

#include <iostream>
using namespace std;

// =========================
// Définition de la classe Pile
// =========================
class Pile {
private:
    int* tab;        // tableau pour stocker les éléments
    int sommet;      // position du dernier élément empilé
    int tailleMax;   // capacité maximale de la pile

public:
    // --- Constructeur ---
    Pile(int taille = 10) { // taille par défaut = 10
        tailleMax = taille;
        tab = new int[tailleMax];
        sommet = -1; // -1 signifie que la pile est vide
    }

    // --- Destructeur ---
    ~Pile() {
        delete[] tab;
    }

    // --- Empiler un élément ---
    void push(int valeur) {
        if (sommet < tailleMax - 1) {
            sommet++;
            tab[sommet] = valeur;
        } else {
            cout << "Erreur : la pile est pleine !" << endl;
        }
    }

    // --- Dépiler un élément ---
    int pop() {
        if (sommet >= 0) {
            int valeur = tab[sommet];
            sommet--;
            return valeur;
        } else {
            cout << "Erreur : la pile est vide !" << endl;
            return -1; // valeur indicative d’erreur
        }
    }

    // --- Vérifier si la pile est vide ---
    bool estVide() {
        return (sommet == -1);
    }

    // --- Afficher la pile ---
    void afficher() {
        if (estVide()) {
            cout << "Pile vide." << endl;
        } else {
            cout << "Contenu de la pile : ";
            for (int i = 0; i <= sommet; i++) {
                cout << tab[i] << " ";
            }
            cout << endl;
        }
    }
};

// =========================
// Programme principal
// =========================
int main() {
    // Création de deux piles
    Pile p1(5);
    Pile p2(3);

    cout << "Empilage dans p1 : " << endl;
    p1.push(10);
    p1.push(20);
    p1.push(30);
    p1.afficher();

    cout << "Dépilage de p1 : " << endl;
    cout << "Élément dépilé : " << p1.pop() << endl;
    p1.afficher();

    cout << "\nEmpilage dans p2 : " << endl;
    p2.push(100);
    p2.push(200);
    p2.afficher();

    cout << "Dépilage de p2 : " << endl;
    cout << "Élément dépilé : " << p2.pop() << endl;
    p2.afficher();

    return 0;
}
//exercice 2 

#include <iostream>
using namespace std;

// ============================
// Définition de la classe Fichier
// ============================
class Fichier {
private:
    char* P;       // pointeur vers la zone mémoire du fichier
    int longueur;  // taille du fichier (en octets)

public:
    // --- Constructeur ---
    Fichier() {
        P = nullptr;
        longueur = 0;
        cout << "Constructeur : Fichier créé." << endl;
    }

    // --- Destructeur ---
    ~Fichier() {
        if (P != nullptr) {
            delete[] P; // libération de la mémoire
            cout << "Destructeur : mémoire libérée." << endl;
        }
    }

    // --- Méthode Creation ---
    void Creation(int taille) {
        longueur = taille;
        P = new char[longueur]; // allocation dynamique
        cout << "Création : " << longueur << " octets alloués." << endl;
    }

    // --- Méthode Remplit ---
    void Remplit() {
        if (P == nullptr) {
            cout << "Erreur : aucune zone mémoire allouée !" << endl;
            return;
        }

        // Remplissage arbitraire : par exemple lettres A, B, C, ...
        for (int i = 0; i < longueur; i++) {
            P[i] = 'A' + (i % 26);
        }
        cout << "Remplissage effectué." << endl;
    }

    // --- Méthode Affiche ---
    void Affiche() {
        if (P == nullptr) {
            cout << "Erreur : aucune zone mémoire à afficher !" << endl;
            return;
        }

        cout << "Contenu du fichier (" << longueur << " octets) : ";
        for (int i = 0; i < longueur; i++) {
            cout << P[i];
        }
        cout << endl;
    }
};

// ============================
// Programme principal (main)
// ============================
int main() {
    cout << "--- Début du programme ---" << endl;

    // Création dynamique d’un objet Fichier
    Fichier* f = new Fichier();

    // Appel des méthodes
    f->Creation(10);    // alloue 10 octets
    f->Remplit();        // remplit la zone mémoire
    f->Affiche();        // affiche le contenu

    // Destruction de l’objet
    delete f;  // déclenche le destructeur automatiquement

    cout << "--- Fin du programme ---" << endl;
    return 0;
}

// exercice 3 

#include <iostream>
using namespace std;

// ============================
// Structure de base : un élément de la liste
// ============================
struct Element {
    int valeur;          // la donnée contenue dans le nœud
    Element* suivant;    // pointeur vers l’élément suivant
};

// ============================
// Classe Liste simplement chaînée
// ============================
class Liste {
private:
    Element* tete; // pointeur vers le premier élément de la liste

public:
    // --- Constructeur ---
    Liste() {
        tete = nullptr;
        cout << "Liste créée." << endl;
    }

    // --- Destructeur ---
    ~Liste() {
        while (tete != nullptr) {
            supprimerDebut();  // on supprime tous les éléments pour libérer la mémoire
        }
        cout << "Liste détruite et mémoire libérée." << endl;
    }

    // --- Ajouter un élément au début ---
    void ajouterDebut(int valeur) {
        Element* nouveau = new Element;  // allouer un nouveau nœud
        nouveau->valeur = valeur;
        nouveau->suivant = tete;         // l'ancien premier devient le suivant
        tete = nouveau;                  // le nouveau devient la tête
        cout << "Ajouté " << valeur << " au début de la liste." << endl;
    }

    // --- Supprimer un élément au début ---
    void supprimerDebut() {
        if (tete == nullptr) {
            cout << "Liste vide, rien à supprimer." << endl;
            return;
        }
        Element* temp = tete;   // garder le premier élément
        tete = tete->suivant;   // passer au suivant
        delete temp;            // libérer la mémoire
        cout << "Élément supprimé au début." << endl;
    }

    // --- Afficher la liste ---
    void afficher() {
        if (tete == nullptr) {
            cout << "Liste vide." << endl;
            return;
        }

        cout << "Contenu de la liste : ";
        Element* courant = tete;
        while (courant != nullptr) {
            cout << courant->valeur << " -> ";
            courant = courant->suivant;
        }
        cout << "NULL" << endl;
    }
};

// ============================
// Programme principal
// ============================
int main() {
    cout << "--- Début du programme ---" << endl;

    Liste maListe;

    maListe.ajouterDebut(10);
    maListe.ajouterDebut(20);
    maListe.ajouterDebut(30);

    maListe.afficher();

    maListe.supprimerDebut();
    maListe.afficher();

    cout << "--- Fin du programme ---" << endl;
    return 0;
}

// exercice 4 

#include <iostream>
#include <string>
using namespace std;

//////////////////////////////////////////
// Classe Client
//////////////////////////////////////////
class Client {
private:
    int id;
    string nom;
    string prenom;

public:
    // --- Constructeur par défaut ---
    Client() : id(0), nom(""), prenom("") {
        cout << "Client créé (vide)" << endl;
    }

    // --- Constructeur avec paramètres ---
    Client(int i, string n, string p) : id(i), nom(n), prenom(p) {
        cout << "Client créé : " << nom << " " << prenom << endl;
    }

    // --- Constructeur de copie ---
    Client(const Client& c) {
        id = c.id;
        nom = c.nom;
        prenom = c.prenom;
        cout << "Client copié : " << nom << " " << prenom << endl;
    }

    // --- Destructeur ---
    ~Client() {
        cout << "Destructeur Client : " << nom << " " << prenom << endl;
    }

    // --- Méthode d'affichage ---
    void afficher() const {
        cout << "Client [ID=" << id << ", Nom=" << nom << ", Prénom=" << prenom << "]" << endl;
    }
};

//////////////////////////////////////////
// Classe Compte
//////////////////////////////////////////
class Compte {
private:
    int numero;
    float solde;
    Client* client;                 // pointeur vers un objet Client
    static int nbComptes;           // variable statique : nombre total de comptes

public:
    // --- Constructeur par défaut ---
    Compte() {
        numero = 0;
        solde = 0.0;
        client = nullptr;
        nbComptes++;
        cout << "Compte créé (vide)" << endl;
    }

    // --- Constructeur avec paramètres ---
    Compte(int num, float s, const Client& c) {
        numero = num;
        solde = s;
        client = new Client(c);     // copie profonde du client
        nbComptes++;
        cout << "Compte créé : numéro " << numero << " - solde " << solde << endl;
    }

    // --- Constructeur de copie ---
    Compte(const Compte& c) {
        numero = c.numero;
        solde = c.solde;
        client = new Client(*c.client);   // copie profonde du client
        nbComptes++;
        cout << "Compte copié : numéro " << numero << endl;
    }

    // --- Destructeur ---
    ~Compte() {
        delete client;  // libère la mémoire du client associé
        nbComptes--;
        cout << "Compte détruit : numéro " << numero << endl;
    }

    // --- Méthode d'affichage ---
    void afficher() const {
        cout << "\n===== Informations du compte =====" << endl;
        cout << "Numéro de compte : " << numero << endl;
        cout << "Solde : " << solde << " €" << endl;
        if (client != nullptr) {
            client->afficher();
        } else {
            cout << "Aucun client associé." << endl;
        }
        cout << "==================================" << endl;
    }

    // --- Méthode statique pour afficher le nombre total de comptes ---
    static void afficherNbComptes() {
        cout << "Nombre total de comptes existants : " << nbComptes << endl;
    }

    // --- Accesseur du solde ---
    float getSolde() const { return solde; }

    // --- Mutateur du solde ---
    void setSolde(float s) { solde = s; }
};

// Initialisation de la variable statique
int Compte::nbComptes = 0;

//////////////////////////////////////////
// Fonction utilitaire
//////////////////////////////////////////
inline float calculInteret(float solde, float taux) {
    // inline : la fonction est courte => gain de performance, pas de surcharge d’appel
    return solde + (solde * taux / 100);
}

//////////////////////////////////////////
// Programme principal
//////////////////////////////////////////
int main() {
    cout << "\n=== Début du programme ===\n" << endl;

    // 1. Création de clients
    Client c1(1, "Dupont", "Jean");
    Client c2(2, "Martin", "Sophie");

    // 2. Création de comptes
    Compte compte1(1001, 1500.0, c1);
    Compte compte2(1002, 2500.0, c2);

    Compte::afficherNbComptes();

    // 3. Affichage des comptes
    compte1.afficher();
    compte2.afficher();

    // 4. Copie d’un compte
    Compte compte3 = compte1; // constructeur de copie
    Compte::afficherNbComptes();

    // 5. Application d’intérêts
    float nouveauSolde = calculInteret(compte1.getSolde(), 5.0); // taux 5%
    compte1.setSolde(nouveauSolde);
    cout << "\nAprès calcul des intérêts (5%) : " << endl;
    compte1.afficher();

    // 6. Destruction de comptes
    {
        Compte compteTemp(2000, 500.0, c2);
        Compte::afficherNbComptes();
    } // compteTemp détruit automatiquement ici

    Compte::afficherNbComptes();

    cout << "\n=== Fin du programme ===\n" << endl;
    return 0;
}
 
// Questions de réflexion :
// 1 Différence entre copie superficielle et copie profonde

Copie superficielle (shallow copy)
→ On copie uniquement les valeurs des attributs, y compris les adresses mémoire (pointeurs).
Deux objets pointent alors vers la même zone mémoire.
 

Copie profonde (deep copy)
→ On crée une nouvelle zone mémoire et on copie le contenu des données.
Chaque objet a sa propre copie indépendante.
// 2 Pourquoi le compteur du nombre de comptes doit-il être statique ?

Si la variable n’était pas statique, chaque compte aurait son propre compteur séparé → impossible de suivre le total global.

// 3 Différence entre méthode statique et méthode normale

Une méthode statique agit au niveau de la classe, alors qu’une méthode normale agit au niveau d’un objet.

// 4 Quand rendre une fonction inline ?

On la déclare inline quand :

la fonction est courte (1 à 3 lignes),

elle est appelée souvent,

elle ne contient pas de boucles lourdes ni d’accès complexes.

// 5 Que se passe-t-il si on oublie de libérer la mémoire dans le destructeur ?

Si on oublie de faire delete dans le destructeur :

. La mémoire allouée (par new) n’est jamais rendue au système.

. Le programme conserve cette mémoire inutilement → fuite mémoire (memory leak).

. À long terme :

. la mémoire du programme grossit inutilement,

. le système peut ralentir, voire planter.