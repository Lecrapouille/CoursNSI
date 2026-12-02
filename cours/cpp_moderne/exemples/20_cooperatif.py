# Multitâche coopératif en Python : chaque tâche rend la main avec yield.
# Lancer : python3 20_cooperatif.py
def tache(nom, n):
    for i in range(n):
        print(f"{nom} : étape {i}")
        yield                      # « je rends la main à l'ordonnanceur »

file = [tache("A", 3), tache("B", 2)]
while file:                        # ordonnanceur tourniquet, en 5 lignes
    t = file.pop(0)
    try:
        next(t)                    # reprendre t jusqu'à son prochain yield
        file.append(t)             # pas finie : en fin de file
    except StopIteration:
        pass                       # finie : on l'oublie
