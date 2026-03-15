#include "graphe.h"

int main() {
    graphe g("arcs.csv", "nodes.csv");

    cout << g.getNombreDeNoeuds() << " noeuds lus." << endl;
    cout << g.getNombreDArcs() << " arcs lus." << endl << endl;

    g.degre(5);
    cout << endl;

    g.chemin("152293", "152294");
    cout << endl;

    g.pluscourtchemin("152293", "152294");
    cout << endl;

    g.itineraire("Avenue du Moulin de Notre-Dame", "Avenue de la Cabrière");

    return 0;
}