# Simulateur de serre en C++

Mini-projet de programmation C++ (Licence 2 Informatique, Système Industriel).
Le programme simule le contrôle-commande d'une serre : deux capteurs (humidité du sol et température), une pompe d'irrigation et une ventilation. Tout est simulé en mémoire, il n'y a aucun matériel réel.

## Ce que fait le programme

À chaque cycle de simulation :

1. l'environnement évolue (le sol sèche, la température monte, la pompe et la ventilation compensent) ;
2. les capteurs lisent leur valeur ;
3. le régulateur compare les mesures aux seuils et décide d'activer ou d'arrêter la pompe et la ventilation ;
4. tout ce qui se passe est écrit dans un fichier journal horodaté.

Si un capteur donne une valeur impossible, le programme ne plante pas : il note l'erreur dans le journal, coupe la pompe par sécurité et continue. Après 3 cycles de suite en erreur, il fait un arrêt d'urgence.

## Organisation des fichiers

```
.
├── entetes/            fichiers .hpp
├── src/                fichiers .cpp 
├── exemples/
│   └── journal_exemple.log
├── main.cpp
├── .gitignore
└── README.md
```

Les classes :

 Classe : Rôle 
 `Erreur`, `ErreurCapteur`, `ErreurConfiguration` : les exceptions du projet 
 `Environnement` : l'état physique de la serre (humidité, température) et son évolution 
 `Capteur` (abstraite) : classe de base des capteurs, avec `lire()` virtuelle pure 
 `CapteurHumidite`, `CapteurTemperature` : capteurs concrets, ils vérifient que la valeur est plausible 
 `Actionneur` : un état ON/OFF, utilisé pour la pompe et la ventilation 
 `Seuils` : les seuils de régulation, validés à la construction 
 `Regulateur` : la décision (activer, désactiver, ne rien faire) 
 `Journal` : l'écriture du fichier journal 
 `SimulateurSerre` : relie tout le reste et exécute les cycles 

## Compilation

Il faut un compilateur compatible C++17 (g++ ou clang++). Depuis la racine du projet :

```
g++ -std=c++17 -Wall -Wextra -I entetes src/*.cpp -o serre
```

## Utilisation

```
./serre.exe (sous Windows)
```

Un menu s'affiche :

1. **Configurer les seuils** : humidité d'activation et d'arrêt de la pompe, température d'activation et d'arrêt de la ventilation. Si les valeurs sont incohérentes, elles sont refusées et l'ancienne configuration est gardée.
2. **Configurer les conditions initiales** : humidité et température de départ.
3. **Activer ou désactiver un défaut de capteur** : sert à tester la gestion des erreurs.
4. **Lancer une simulation** : on donne le nombre de cycles, le journal est écrit dans `journal.log`.
5. **Quitter**.

Valeurs par défaut : pompe activée sous 35 % d'humidité et arrêtée à partir de 45 %, ventilation activée au-dessus de 35 °C et arrêtée sous 30 °C.

Les seuils ont un écart entre l'activation et l'arrêt (hystérésis). Sans ça, la pompe s'allumerait et s'éteindrait en boucle autour d'une seule valeur.

## Format du journal

Chaque ligne a la forme `[date heure] CODE message`. Les codes sont `LECTURE`, `SEUIL_DEPASSE`, `SEUIL_OK`, `COMMANDE`, `ERREUR_CAPTEUR` et `INFO`. Exemple de format :

```
[2026-11-28 22:47:24] INFO Demarrage simulation
[2026-11-28 22:47:24] LECTURE Capteur d'humidite = 34.500000
[2026-11-28 22:47:24] SEUIL_DEPASSE Humidite<35.000000 -> Pompe ACTIVEE
[2026-11-28 22:47:24] COMMANDE Pompe ACTIVEE
```

Le fichier est ouvert en ajout : les anciennes exécutions ne sont pas effacées. Un vrai journal généré par le programme est dans `exemples/journal_exemple.log`.

## Choix de conception

- **Polymorphisme pour les capteurs** : le simulateur garde ses capteurs dans un `std::vector<std::unique_ptr<Capteur>>` et les lit tous de la même façon, sans connaître leur type. Ajouter un troisième capteur ne demande pas de modifier la boucle.
- **Le régulateur ne connaît rien d'autre que les seuils** : il prend une mesure et renvoie une commande. Du coup, on peut le tester sans fichier ni capteur.
- **Les capteurs lisent l'environnement mais ne le modifient jamais** (référence constante).
- **Les erreurs sont attrapées dans la boucle** pour que le programme continue après une panne de capteur.

## Limites

- Les valeurs sont simulées avec un modèle très simple (pas fixes par cycle), pas mesurées.
- Pas de matériel réel, pas de temps réel : un cycle correspond à un pas de simulation, pas à une durée.
- L'injection de défaut est continue : on ne peut pas simuler une panne qui disparaît en cours de simulation depuis le menu.
- Pas de tests automatiques, j'ai testé à la main avec un `main` de test pendant le développement.

## Auteur

Habila-dev (**Habila ADAMOU**), projet réalisé dans le cadre de mon perfectionnement du C++.
