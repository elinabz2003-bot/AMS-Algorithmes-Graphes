#ifndef GRAPHE_H
#define GRAPHE_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <stack>
#include <queue>

using namespace std;

class noeud {
private:
    string id;
    double latitude;
    double longitude;
    int street_count;
    vector<string> arcs_sortants;
    vector<string> arcs_entrants;

public:
    bool visite;

    noeud(string nid, double lat, double lon, int sc);
    noeud();
    ~noeud();

    string getId() const;
    double getLatitude() const;
    double getLongitude() const;
    int getStreetCount() const;
    const vector<string>& getArcsSortants() const;
    const vector<string>& getArcsEntrants() const;

    void ajouterArcSortant(const string& arcId);
    void ajouterArcEntrant(const string& arcId);
    void viderIncidence();
    void affiche() const;
};

class arc {
private:
    string id;
    string origine;
    string destination;
    double longueur;
    string nom;
    string type_route;
    bool oneway;
    bool reversed;

public:
    arc(string arc_id, string o, string d, double len, string nom_route, string type, bool sens_unique, bool sens_reversed);
    arc();
    ~arc();

    string getId() const;
    string getOrigine() const;
    string getDestination() const;
    double getLongueur() const;
    string getNom() const;
    string getTypeRoute() const;
    bool isOneway() const;
    bool isReversed() const;
    void affiche() const;
};

class graphe {
private:
    unordered_map<string, noeud*> lesnoeuds;
    unordered_map<string, arc*> lesarcs;
    int nombredenoeuds;
    int nombredarcs;

    vector<string> reconstruireCheminArcs(
        const string& origine,
        const string& destination,
        const unordered_map<string, string>& precedent,
        const unordered_map<string, string>& arcUtilise
    ) const;

    void afficherArcsDuChemin(const vector<string>& cheminArcs, const string& titre) const;
    vector<string> extraireRuesDuChemin(const vector<string>& cheminArcs) const;
    string nomLogiqueArc(const arc* a) const;

public:
    graphe();
    graphe(const string& fichierarcs, const string& fichiernoeuds);
    ~graphe();

    int lecture_noeuds(const string& fichier);
    int lecture_arcs(const string& fichier);
    void liste_incidence();
    void affiche_noeuds() const;
    void affiche_arcs() const;
    void affiche() const;
    void degre(int n) const;
    int chemin(const string& origine, const string& destination);
    int pluscourtchemin(const string& origine, const string& destination);
    int itineraire(const string& origine, const string& destination);

    int getNombreDeNoeuds() const;
    int getNombreDArcs() const;
};

#endif