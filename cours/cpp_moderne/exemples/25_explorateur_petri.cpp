// Explorateur de marquages : traduire deux threads + deux mutex en réseau de Petri,
// puis parcourir TOUS les marquages accessibles pour chercher un interblocage.
// Programme modélisé : saisir() / calibrer() de 22_interblocage.cpp.
// Compiler : g++ -std=c++20 -O2 25_explorateur_petri.cpp -o explorateur_petri
#include <cstdio>
#include <map>
#include <queue>
#include <string>
#include <vector>

using Marquage = std::vector<int>;   // nombre de jetons dans chaque place

struct Transition
{
    std::string nom;
    std::vector<int> entrees;         // places consommées (un jeton chacune)
    std::vector<int> sorties;         // places produites
};

struct Reseau
{
    std::vector<std::string> places;
    std::vector<Transition> transitions;
    Marquage initial;
    std::vector<int> fin;             // places qui doivent être marquées à la fin normale
};

bool franchissable(const Transition& t, const Marquage& m)
{
    for (int p : t.entrees)
        if (m[p] == 0) return false;
    return true;
}

Marquage franchir(const Transition& t, Marquage m)
{
    for (int p : t.entrees) --m[p];
    for (int p : t.sorties) ++m[p];
    return m;
}

std::string afficher(const Reseau& r, const Marquage& m)
{
    std::string s = "{";
    for (std::size_t p = 0; p < m.size(); ++p)
        if (m[p] > 0) s += (s.size() > 1 ? ", " : "") + r.places[p];
    return s + "}";
}

// Parcours en largeur du graphe des marquages accessibles.
void explorer(const char* titre, const Reseau& r)
{
    std::printf("=== %s ===\n", titre);
    std::map<Marquage, std::pair<Marquage, int>> parent;   // marquage -> (précédent, transition)
    std::queue<Marquage> a_voir;
    parent[r.initial] = {r.initial, -1};
    a_voir.push(r.initial);
    int blocages = 0;

    while (!a_voir.empty())
    {
        Marquage m = a_voir.front();
        a_voir.pop();
        bool vivant = false;
        for (std::size_t i = 0; i < r.transitions.size(); ++i)
        {
            if (!franchissable(r.transitions[i], m)) continue;
            vivant = true;
            Marquage suivant = franchir(r.transitions[i], m);
            if (!parent.contains(suivant))
            {
                parent[suivant] = {m, int(i)};
                a_voir.push(suivant);
            }
        }
        bool termine = true;
        for (int p : r.fin) termine = termine && m[p] > 0;
        if (vivant || termine) continue;

        // Marquage mort, mais le travail n'est pas fini : interblocage. On remonte le chemin.
        ++blocages;
        std::vector<int> chemin;
        for (Marquage x = m; parent[x].second >= 0; x = parent[x].first)
            chemin.insert(chemin.begin(), parent[x].second);
        std::printf("💥 interblocage : %s\n   scénario :", afficher(r, m).c_str());
        for (int t : chemin) std::printf(" %s ;", r.transitions[t].nom.c_str());
        std::printf("\n");
    }
    std::printf("%zu marquages accessibles, %d interblocage(s)\n\n", parent.size(), blocages);
}

int main()
{
    // Places :          0     1     2     3     4     5     6     7     8       9
    std::vector<std::string> places = {"A0", "A1", "A2", "A3", "B0", "B1", "B2", "B3", "Bras", "Camera"};
    enum { A0, A1, A2, A3, B0, B1, B2, B3, BRAS, CAMERA };

    // Thread A = saisir()   : lock(bras)   ; lock(camera) ; unlock les deux
    // Thread B = calibrer() : lock(camera) ; lock(bras)   ; unlock les deux
    Reseau faux{places,
                {{"A.lock(bras)", {A0, BRAS}, {A1}},
                 {"A.lock(camera)", {A1, CAMERA}, {A2}},
                 {"A.unlock", {A2}, {A3, BRAS, CAMERA}},
                 {"B.lock(camera)", {B0, CAMERA}, {B1}},
                 {"B.lock(bras)", {B1, BRAS}, {B2}},
                 {"B.unlock", {B2}, {B3, BRAS, CAMERA}}},
                {1, 0, 0, 0, 1, 0, 0, 0, 1, 1},
                {A3, B3}};
    explorer("saisir / calibrer : ordres opposés", faux);

    // Correction : calibrer() prend aussi bras PUIS camera (même ordre partout).
    Reseau juste = faux;
    juste.transitions[3] = {"B.lock(bras)", {B0, BRAS}, {B1}};
    juste.transitions[4] = {"B.lock(camera)", {B1, CAMERA}, {B2}};
    explorer("correction : même ordre partout", juste);
}
