// Algèbre (max,+) : simuler un graphe d'événements et trouver son circuit critique.
// Cellule robotisée : M1 (usinage 10 s), M2 (contrôle 6 s), un seul robot.
// Compiler : g++ -std=c++20 -O2 24_max_plus.cpp -o max_plus
#include <algorithm>
#include <cstdio>
#include <limits>
#include <vector>

using Matrice = std::vector<std::vector<double>>;
using Vecteur = std::vector<double>;

constexpr double eps = -std::numeric_limits<double>::infinity();   // ε = −∞, le « zéro » de (max,+)

// ⊕ = max, ⊗ = + :  (A ⊗ x)_i = max_j (A_ij + x_j)
Vecteur produit(const Matrice& A, const Vecteur& x)
{
    Vecteur y(x.size(), eps);
    for (std::size_t i = 0; i < A.size(); ++i)
        for (std::size_t j = 0; j < x.size(); ++j)
            y[i] = std::max(y[i], A[i][j] + x[j]);   // −∞ + a = −∞ : ε absorbant
    return y;
}

// Algorithme de Karp (1978) : λ = max_v min_k (D_n(v) − D_k(v)) / (n − k)
// D_k(v) = poids maximal d'un chemin de k arcs du sommet 0 vers v.
// Convention : A[i][j] = poids de l'arc j → i.
double karp(const Matrice& A)
{
    const std::size_t n = A.size();
    std::vector<Vecteur> D(n + 1, Vecteur(n, eps));
    D[0][0] = 0;
    for (std::size_t k = 1; k <= n; ++k)
        D[k] = produit(A, D[k - 1]);

    double lambda = eps;
    for (std::size_t v = 0; v < n; ++v)
    {
        if (D[n][v] == eps) continue;
        double pire = std::numeric_limits<double>::infinity();
        for (std::size_t k = 0; k < n; ++k)
            if (D[k][v] != eps)
                pire = std::min(pire, (D[n][v] - D[k][v]) / double(n - k));
        lambda = std::max(lambda, pire);
    }
    return lambda;
}

void etudier(const char* nom, const Matrice& A, const char* noms[])
{
    std::printf("=== %s ===\n", nom);
    Vecteur x(A.size(), 0.0);                  // x(0) = 0 : tout est prêt à t = 0
    for (int k = 1; k <= 6; ++k)
    {
        Vecteur suivant = produit(A, x);
        std::printf("x(%d) =", k);
        for (std::size_t i = 0; i < x.size(); ++i)
            std::printf("  %s = %3.0f", noms[i], suivant[i]);
        std::printf("   (écart : %+.0f)\n", suivant[0] - x[0]);
        x = suivant;
    }
    const double lambda = karp(A);
    std::printf("temps de cycle λ = %.1f s  →  %.0f pièces/heure\n\n", lambda, 3600.0 / lambda);
}

int main()
{
    // Séquence S1 : le robot traite une pièce de bout en bout (charger, transférer, évacuer).
    //   b(k) = max(14 + b(k−1), 15 + c(k−1))      c(k) = max(22 + b(k−1), 23 + c(k−1))
    const char* noms_s1[] = {"b", "c"};
    etudier("S1 : une pièce à la fois", {{14, 15}, {22, 23}}, noms_s1);

    // Séquence S2 : après le transfert vers M2, le robot recharge M1 tout de suite.
    //   â(k) = max(15 + â(k−1), 6 + c(k−1))       c(k) = max(20 + â(k−1), 11 + c(k−1))
    const char* noms_s2[] = {"a", "c"};
    etudier("S2 : deux pièces dans la cellule", {{15, 6}, {20, 11}}, noms_s2);

    // Exemple du cours, cyclicité 2 : λ = (7 + 2) / 2 = 4,5
    const char* noms_ex[] = {"x1", "x2"};
    etudier("Exemple 2×2", {{3, 7}, {2, 4}}, noms_ex);
}
