#include "graphe.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <utility>

using namespace std;

namespace {
    string trim(const string& s) {
        size_t debut = 0;
        while (debut < s.size() && isspace(static_cast<unsigned char>(s[debut]))) {
            ++debut;
        }

        size_t fin = s.size();
        while (fin > debut && isspace(static_cast<unsigned char>(s[fin - 1]))) {
            --fin;
        }

        return s.substr(debut, fin - debut);
    }

    string stripOuterQuotes(string s) {
        s = trim(s);

        bool changed = true;
        while (changed && s.size() >= 2) {
            changed = false;
            if ((s.front() == '"' && s.back() == '"') || (s.front() == '\'' && s.back() == '\'')) {
                s = trim(s.substr(1, s.size() - 2));
                changed = true;
            }
        }

        return s;
    }

    string normalizeQuotedText(string s) {
        s = trim(s);

        size_t pos = 0;
        while ((pos = s.find("\"\"", pos)) != string::npos) {
            s.replace(pos, 2, "\"");
        }

        return stripOuterQuotes(s);
    }

    vector<string> splitTopLevel(const string& s) {
        vector<string> result;
        string current;
        int bracketDepth = 0;
        bool inSingle = false;
        bool inDouble = false;

        for (char c : s) {
            if (c == '\'' && !inDouble) {
                inSingle = !inSingle;
                current += c;
                continue;
            }
            if (c == '"' && !inSingle) {
                inDouble = !inDouble;
                current += c;
                continue;
            }

            if (!inSingle && !inDouble) {
                if (c == '[') {
                    ++bracketDepth;
                } else if (c == ']') {
                    --bracketDepth;
                } else if (c == ',' && bracketDepth == 0) {
                    result.push_back(trim(current));
                    current.clear();
                    continue;
                }
            }

            current += c;
        }

        if (!current.empty()) {
            result.push_back(trim(current));
        }

        return result;
    }

    string listValueToString(string s) {
        s = trim(s);
        if (s.size() < 2 || s.front() != '[' || s.back() != ']') {
            return normalizeQuotedText(s);
        }

        s = s.substr(1, s.size() - 2);
        vector<string> items = splitTopLevel(s);
        string result;

        for (const string& item : items) {
            string propre = normalizeQuotedText(item);
            if (propre.empty()) {
                continue;
            }
            if (!result.empty()) {
                result += " / ";
            }
            result += propre;
        }

        return result;
    }

    string extractRawValue(const string& data, const string& key) {
        string token = "'" + key + "':";
        size_t pos = data.find(token);
        if (pos == string::npos) {
            return "";
        }

        pos += token.size();
        while (pos < data.size() && isspace(static_cast<unsigned char>(data[pos]))) {
            ++pos;
        }

        string value;
        bool inSingle = false;
        bool inDouble = false;
        int squareDepth = 0;
        int angleDepth = 0;
        int parenDepth = 0;

        for (size_t i = pos; i < data.size(); ++i) {
            char c = data[i];

            if (c == '\'' && !inDouble) {
                inSingle = !inSingle;
                value += c;
                continue;
            }
            if (c == '"' && !inSingle) {
                inDouble = !inDouble;
                value += c;
                continue;
            }

            if (!inSingle && !inDouble) {
                if (c == '[') {
                    ++squareDepth;
                } else if (c == ']') {
                    --squareDepth;
                } else if (c == '<') {
                    ++angleDepth;
                } else if (c == '>') {
                    --angleDepth;
                } else if (c == '(') {
                    ++parenDepth;
                } else if (c == ')') {
                    --parenDepth;
                } else if (c == ',' && squareDepth == 0 && angleDepth == 0 && parenDepth == 0) {
                    break;
                }
            }

            value += c;
        }

        return trim(value);
    }

    bool stringToBool(const string& str) {
        string v = trim(str);
        return v == "True" || v == "true";
    }

    bool contientSommet(const unordered_set<string>& ensemble, const string& valeur) {
        return ensemble.find(valeur) != ensemble.end();
    }
}

noeud::noeud(string nid, double lat, double lon, int sc)
    : id(nid), latitude(lat), longitude(lon), street_count(sc), visite(false) {}

noeud::noeud()
    : id(""), latitude(0.0), longitude(0.0), street_count(0), visite(false) {}

noeud::~noeud() = default;

string noeud::getId() const { return id; }
double noeud::getLatitude() const { return latitude; }
double noeud::getLongitude() const { return longitude; }
int noeud::getStreetCount() const { return street_count; }
const vector<string>& noeud::getArcsSortants() const { return arcs_sortants; }
const vector<string>& noeud::getArcsEntrants() const { return arcs_entrants; }

void noeud::ajouterArcSortant(const string& arcId) { arcs_sortants.push_back(arcId); }
void noeud::ajouterArcEntrant(const string& arcId) { arcs_entrants.push_back(arcId); }
void noeud::viderIncidence() { arcs_sortants.clear(); arcs_entrants.clear(); }

void noeud::affiche() const {
    cout << "ID: " << id << endl;
    cout << "Latitude: " << latitude << " et longitude: " << longitude << endl;
    cout << "Nombre de routes: " << street_count << endl;

    cout << "ID des arcs entrants : ";
    for (const auto& arcId : arcs_entrants) {
        cout << arcId << " ";
    }
    cout << endl;

    cout << "ID des arcs sortants : ";
    for (const auto& arcId : arcs_sortants) {
        cout << arcId << " ";
    }
    cout << endl << endl;
}

arc::arc(string arc_id, string o, string d, double len, string nom_route, string type, bool sens_unique, bool sens_reversed)
    : id(arc_id), origine(o), destination(d), longueur(len), nom(nom_route), type_route(type), oneway(sens_unique), reversed(sens_reversed) {}

arc::arc()
    : id(""), origine(""), destination(""), longueur(0.0), nom(""), type_route(""), oneway(false), reversed(false) {}

arc::~arc() = default;

string arc::getId() const { return id; }
string arc::getOrigine() const { return origine; }
string arc::getDestination() const { return destination; }
double arc::getLongueur() const { return longueur; }
string arc::getNom() const { return nom; }
string arc::getTypeRoute() const { return type_route; }
bool arc::isOneway() const { return oneway; }
bool arc::isReversed() const { return reversed; }

void arc::affiche() const {
    cout << "ID : " << id << endl;
    cout << "Origine : " << origine << " et Destination : " << destination << endl;
    cout << "Longueur : " << longueur << " mètres" << endl;
    cout << "Nom : " << (nom.empty() ? "Inconnu" : nom) << endl;
    cout << "Type de route : " << (type_route.empty() ? "Inconnu" : type_route) << endl;
    cout << "Sens unique : " << (oneway ? "Oui" : "Non")
         << " ou sens inversé : " << (reversed ? "Oui" : "Non") << endl;
    cout << endl;
}

graphe::graphe() : nombredenoeuds(0), nombredarcs(0) {}

graphe::graphe(const string& fichierarcs, const string& fichiernoeuds)
    : nombredenoeuds(0), nombredarcs(0) {
    lecture_noeuds(fichiernoeuds);
    lecture_arcs(fichierarcs);
    liste_incidence();
}

graphe::~graphe() {
    for (auto& p : lesnoeuds) {
        delete p.second;
    }
    for (auto& p : lesarcs) {
        delete p.second;
    }
}

string graphe::nomLogiqueArc(const arc* a) const {
    if (a == nullptr) {
        return "";
    }
    return a->getNom().empty() ? a->getId() : a->getNom();
}

vector<string> graphe::reconstruireCheminArcs(
    const string& origine,
    const string& destination,
    const unordered_map<string, string>& precedent,
    const unordered_map<string, string>& arcUtilise
) const {
    vector<string> cheminArcs;
    string courant = destination;

    while (courant != origine) {
        auto itArc = arcUtilise.find(courant);
        auto itPrec = precedent.find(courant);

        if (itArc == arcUtilise.end() || itPrec == precedent.end()) {
            return {};
        }

        cheminArcs.push_back(itArc->second);
        courant = itPrec->second;
    }

    reverse(cheminArcs.begin(), cheminArcs.end());
    return cheminArcs;
}

void graphe::afficherArcsDuChemin(const vector<string>& cheminArcs, const string& titre) const {
    cout << titre << endl;
    for (const string& arcId : cheminArcs) {
        auto itArc = lesarcs.find(arcId);
        if (itArc == lesarcs.end()) {
            continue;
        }

        arc* a = itArc->second;
        cout << "- " << nomLogiqueArc(a)
             << " (" << a->getOrigine() << " -> " << a->getDestination() << ")" << endl;
    }
}

vector<string> graphe::extraireRuesDuChemin(const vector<string>& cheminArcs) const {
    vector<string> rues;

    for (const string& arcId : cheminArcs) {
        auto itArc = lesarcs.find(arcId);
        if (itArc == lesarcs.end()) {
            continue;
        }

        string rue = nomLogiqueArc(itArc->second);
        if (rues.empty() || rues.back() != rue) {
            rues.push_back(rue);
        }
    }

    return rues;
}

int graphe::lecture_noeuds(const string& fichier) {
    ifstream file(fichier);
    if (!file.is_open()) {
        cout << "Erreur d'ouverture du fichier : " << fichier << endl;
        return 0;
    }

    string ligne;
    int count = 0;

    while (getline(file, ligne)) {
        if (trim(ligne).empty()) {
            continue;
        }

        stringstream ss(ligne);
        string id, data;
        getline(ss, id, ',');
        getline(ss, data);

        id = trim(id);
        data = stripOuterQuotes(trim(data));

        string yStr = extractRawValue(data, "y");
        string xStr = extractRawValue(data, "x");
        string streetStr = extractRawValue(data, "street_count");

        if (id.empty() || yStr.empty() || xStr.empty() || streetStr.empty()) {
            continue;
        }

        try {
            double latitude = stod(normalizeQuotedText(yStr));
            double longitude = stod(normalizeQuotedText(xStr));
            int street_count = stoi(normalizeQuotedText(streetStr));

            if (lesnoeuds.find(id) == lesnoeuds.end()) {
                lesnoeuds[id] = new noeud(id, latitude, longitude, street_count);
                ++count;
            }
        } catch (const exception&) {
            cout << "Ligne de noeud ignorée : " << ligne << endl;
        }
    }

    nombredenoeuds = count;
    return count;
}

int graphe::lecture_arcs(const string& fichier) {
    ifstream file(fichier);
    if (!file.is_open()) {
        cout << "Erreur d'ouverture du fichier : " << fichier << endl;
        return 0;
    }

    string ligne;
    int count = 0;
    unordered_map<string, int> occurrencesId;

    while (getline(file, ligne)) {
        if (trim(ligne).empty()) {
            continue;
        }

        stringstream ss(ligne);
        string origine, destination, data;
        getline(ss, origine, ',');
        getline(ss, destination, ',');
        getline(ss, data);

        origine = trim(origine);
        destination = trim(destination);
        data = stripOuterQuotes(trim(data));

        string nameRaw = extractRawValue(data, "name");
        string highwayRaw = extractRawValue(data, "highway");
        string onewayRaw = extractRawValue(data, "oneway");
        string reversedRaw = extractRawValue(data, "reversed");
        string lengthRaw = extractRawValue(data, "length");

        if (origine.empty() || destination.empty() || lengthRaw.empty()) {
            continue;
        }

        string nom = listValueToString(nameRaw);
        string type = listValueToString(highwayRaw);
        bool oneway = stringToBool(normalizeQuotedText(onewayRaw));
        bool reversed = stringToBool(normalizeQuotedText(reversedRaw));

        double longueur = 0.0;
        try {
            longueur = stod(normalizeQuotedText(lengthRaw));
        } catch (const exception&) {
            continue;
        }

        string baseId = nom.empty() ? (origine + "->" + destination) : nom;
        int& occ = occurrencesId[baseId];
        ++occ;
        string id = (occ == 1) ? baseId : (baseId + to_string(occ));

        lesarcs[id] = new arc(id, origine, destination, longueur, nom, type, oneway, reversed);
        ++count;
    }

    nombredarcs = count;
    return count;
}

void graphe::liste_incidence() {
    for (auto& pair : lesnoeuds) {
        pair.second->viderIncidence();
    }

    for (const auto& pair : lesarcs) {
        arc* a = pair.second;

        auto itOrigine = lesnoeuds.find(a->getOrigine());
        if (itOrigine != lesnoeuds.end()) {
            itOrigine->second->ajouterArcSortant(a->getId());
        }

        auto itDestination = lesnoeuds.find(a->getDestination());
        if (itDestination != lesnoeuds.end()) {
            itDestination->second->ajouterArcEntrant(a->getId());
        }
    }
}

void graphe::affiche_noeuds() const {
    for (const auto& pair : lesnoeuds) {
        pair.second->affiche();
    }
}

void graphe::affiche_arcs() const {
    for (const auto& pair : lesarcs) {
        pair.second->affiche();
    }
}

void graphe::affiche() const {
    cout << "Nombre de noeuds : " << nombredenoeuds << endl;
    cout << "Nombre d'arcs : " << nombredarcs << endl;
}

void graphe::degre(int n) const {
    if (n <= 0 || n > nombredenoeuds) {
        cout << "Valeur de n invalide." << endl;
        return;
    }

    vector<pair<string, int>> degres;
    degres.reserve(lesnoeuds.size());

    for (const auto& pair : lesnoeuds) {
        const noeud* nd = pair.second;
        int d = static_cast<int>(nd->getArcsSortants().size() + nd->getArcsEntrants().size());
        degres.push_back({nd->getId(), d});
    }

    sort(degres.begin(), degres.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    cout << "Les " << n << " nœuds avec le plus haut degré :" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "Nœud ID: " << degres[i].first << " - Degré: " << degres[i].second << endl;
    }
}

int graphe::chemin(const string& origine, const string& destination) {
    if (lesnoeuds.find(origine) == lesnoeuds.end()) {
        cout << "Erreur : le nœud d'origine " << origine << " n'existe pas." << endl;
        return 0;
    }
    if (lesnoeuds.find(destination) == lesnoeuds.end()) {
        cout << "Erreur : le nœud de destination " << destination << " n'existe pas." << endl;
        return 0;
    }

    for (auto& pair : lesnoeuds) {
        pair.second->visite = false;
    }

    stack<noeud*> pile;
    unordered_map<string, string> precedent;
    unordered_map<string, string> arcUtilise;

    pile.push(lesnoeuds[origine]);

    bool trouve = false;

    while (!pile.empty()) {
        noeud* courant = pile.top();
        pile.pop();

        if (courant->visite) {
            continue;
        }

        courant->visite = true;

        if (courant->getId() == destination) {
            trouve = true;
            break;
        }

        for (const string& arcId : courant->getArcsSortants()) {
            arc* a = lesarcs[arcId];
            const string& voisinId = a->getDestination();

            if (lesnoeuds.find(voisinId) != lesnoeuds.end() && !lesnoeuds[voisinId]->visite) {
                if (precedent.find(voisinId) == precedent.end()) {
                    precedent[voisinId] = courant->getId();
                    arcUtilise[voisinId] = arcId;
                }
                pile.push(lesnoeuds[voisinId]);
            }
        }
    }

    if (!trouve) {
        cout << "Aucun chemin trouvé entre " << origine << " et " << destination << "." << endl;
        return 0;
    }

    vector<string> cheminArcs = reconstruireCheminArcs(origine, destination, precedent, arcUtilise);
    if (cheminArcs.empty() && origine != destination) {
        cout << "Erreur lors de la reconstruction du chemin." << endl;
        return 0;
    }

    afficherArcsDuChemin(cheminArcs, "Chemin trouvé entre " + origine + " et " + destination + " :");
    cout << "Nombre d'arcs du chemin : " << cheminArcs.size() << endl;
    return static_cast<int>(cheminArcs.size());
}

int graphe::pluscourtchemin(const string& origine, const string& destination) {
    if (lesnoeuds.find(origine) == lesnoeuds.end()) {
        cout << "Erreur : le nœud d'origine " << origine << " n'existe pas." << endl;
        return 0;
    }
    if (lesnoeuds.find(destination) == lesnoeuds.end()) {
        cout << "Erreur : le nœud de destination " << destination << " n'existe pas." << endl;
        return 0;
    }

    for (auto& pair : lesnoeuds) {
        pair.second->visite = false;
    }

    queue<noeud*> file;
    unordered_map<string, string> precedent;
    unordered_map<string, string> arcUtilise;

    file.push(lesnoeuds[origine]);
    lesnoeuds[origine]->visite = true;

    bool trouve = false;

    while (!file.empty()) {
        noeud* courant = file.front();
        file.pop();

        if (courant->getId() == destination) {
            trouve = true;
            break;
        }

        for (const string& arcId : courant->getArcsSortants()) {
            arc* a = lesarcs[arcId];
            const string& voisinId = a->getDestination();

            auto itVoisin = lesnoeuds.find(voisinId);
            if (itVoisin == lesnoeuds.end()) {
                continue;
            }

            if (!itVoisin->second->visite) {
                itVoisin->second->visite = true;
                precedent[voisinId] = courant->getId();
                arcUtilise[voisinId] = arcId;
                file.push(itVoisin->second);
            }
        }
    }

    if (!trouve) {
        cout << "Aucun plus court chemin trouvé entre " << origine << " et " << destination << "." << endl;
        return 0;
    }

    vector<string> cheminArcs = reconstruireCheminArcs(origine, destination, precedent, arcUtilise);
    if (cheminArcs.empty() && origine != destination) {
        cout << "Erreur lors de la reconstruction du plus court chemin." << endl;
        return 0;
    }

    afficherArcsDuChemin(cheminArcs, "Plus court chemin entre " + origine + " et " + destination + " :");
    cout << "Nombre d'arcs du plus court chemin : " << cheminArcs.size() << endl;
    return static_cast<int>(cheminArcs.size());
}

int graphe::itineraire(const string& origine, const string& destination) {
    if (origine.empty() || destination.empty()) {
        cout << "Les noms de rues ne peuvent pas être vides." << endl;
        return 0;
    }

    unordered_set<string> ruesConnues;
    unordered_map<string, unordered_set<string>> grapheRues;

    for (const auto& pair : lesarcs) {
        string rue = nomLogiqueArc(pair.second);
        ruesConnues.insert(rue);
        grapheRues[rue];
    }

    if (!contientSommet(ruesConnues, origine)) {
        cout << "La rue d'origine '" << origine << "' est introuvable." << endl;
        return 0;
    }
    if (!contientSommet(ruesConnues, destination)) {
        cout << "La rue de destination '" << destination << "' est introuvable." << endl;
        return 0;
    }

    if (origine == destination) {
        cout << "Itinéraire trouvé :" << endl;
        cout << "- " << origine << endl;
        cout << "Nombre de rues : 1" << endl;
        return 1;
    }

    for (const auto& pair : lesnoeuds) {
        unordered_set<string> ruesDuNoeud;
        const noeud* nd = pair.second;

        for (const string& arcId : nd->getArcsSortants()) {
            auto itArc = lesarcs.find(arcId);
            if (itArc != lesarcs.end()) {
                ruesDuNoeud.insert(nomLogiqueArc(itArc->second));
            }
        }
        for (const string& arcId : nd->getArcsEntrants()) {
            auto itArc = lesarcs.find(arcId);
            if (itArc != lesarcs.end()) {
                ruesDuNoeud.insert(nomLogiqueArc(itArc->second));
            }
        }

        vector<string> rues(ruesDuNoeud.begin(), ruesDuNoeud.end());
        for (size_t i = 0; i < rues.size(); ++i) {
            for (size_t j = i + 1; j < rues.size(); ++j) {
                grapheRues[rues[i]].insert(rues[j]);
                grapheRues[rues[j]].insert(rues[i]);
            }
        }
    }

    queue<string> file;
    unordered_set<string> visitees;
    unordered_map<string, string> precedent;

    file.push(origine);
    visitees.insert(origine);

    bool trouve = false;

    while (!file.empty()) {
        string rueCourante = file.front();
        file.pop();

        if (rueCourante == destination) {
            trouve = true;
            break;
        }

        for (const string& voisine : grapheRues[rueCourante]) {
            if (visitees.find(voisine) == visitees.end()) {
                visitees.insert(voisine);
                precedent[voisine] = rueCourante;
                file.push(voisine);
            }
        }
    }

    if (!trouve) {
        cout << "Aucun itinéraire trouvé entre la rue '" << origine
             << "' et la rue '" << destination << "'." << endl;
        return 0;
    }

    vector<string> rues;
    string courante = destination;
    while (courante != origine) {
        rues.push_back(courante);
        courante = precedent[courante];
    }
    rues.push_back(origine);
    reverse(rues.begin(), rues.end());

    cout << "Itinéraire trouvé entre '" << origine << "' et '" << destination << "' :" << endl;
    for (const string& rue : rues) {
        cout << "- " << rue << endl;
    }
    cout << "Nombre de rues : " << rues.size() << endl;
    return static_cast<int>(rues.size());
}

int graphe::getNombreDeNoeuds() const { return nombredenoeuds; }
int graphe::getNombreDArcs() const { return nombredarcs; }