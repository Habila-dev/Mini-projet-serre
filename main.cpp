#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include "erreur.hpp"
#include "seuils.hpp"
#include "journal.hpp"
#include "simulateurSerre.hpp"

using namespace std;

static void viderLigne()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static double lireDouble(const std::string& invite)
{
    double valeur{0.0};
    while (true)
    {
        cout << invite;
        if (cin >> valeur)
        {
            viderLigne();
            return valeur;
        }
        if (cin.eof())
        {
            throw runtime_error("Entree fermee");
        }
        viderLigne();
        cout << "Saisie invalide, entrez un nombre." << endl;
    }
}

static int lireEntier(const string& invite)
{
    int valeur{0};
    while (true)
    {
        cout << invite;
        if (cin >> valeur)
        {
            viderLigne();
            return valeur;
        }
        if (cin.eof())
        {
            throw runtime_error("Entree fermee");
        }
        viderLigne();
        cout << "Saisie invalide, entrez un entier." << endl;
    }
}

// Etat de la configuration 

struct Configuration
{
    double humiditeActivation{35.0};
    double humiditeArret{45.0};
    double temperatureActivation{35.0};
    double temperatureArret{30.0};

    double humiditeInitiale{36.0};
    double temperatureInitiale{33.0};

    bool defautHumidite{false};
    bool defautTemperature{false};

    std::string fichierJournal{"journal.log"};
};

// Affichage 

static void afficherMenu(const Configuration& c)
{
    cout << "\n===== Simulateur de serre =====\n"
              << "Seuils humidite    : activation < " << c.humiditeActivation
              << " / arret >= " << c.humiditeArret << endl
              << "Seuils temperature : activation > " << c.temperatureActivation
              << " / arret < " << c.temperatureArret << endl
              << "Conditions initiales : humidite " << c.humiditeInitiale
              << " %, temperature " << c.temperatureInitiale << " C" << endl
              << "Defauts injectes   : humidite " << (c.defautHumidite ? "OUI" : "non")
              << ", temperature " << (c.defautTemperature ? "OUI" : "non") << endl
              << "--------------------------------" << endl
              << "1. Configurer les seuils" << endl
              << "2. Configurer les conditions initiales" << endl
              << "3. Activer / desactiver un defaut de capteur" << endl
              << "4. Lancer une simulation" << endl
              << "5. Quitter" << endl;
}

// Mon menu

static void configurerSeuils(Configuration& c)
{
    double ha = lireDouble("Humidite d'activation (pompe ON si inferieure) : ");
    double hs = lireDouble("Humidite d'arret (pompe OFF si superieure ou egale) : ");
    double ta = lireDouble("Temperature d'activation (ventilation ON si superieure) : ");
    double ts = lireDouble("Temperature d'arret (ventilation OFF si inferieure) : ");

    
    Seuils test(ha, hs, ta, ts);
    (void)test;

    c.humiditeActivation = ha;
    c.humiditeArret = hs;
    c.temperatureActivation = ta;
    c.temperatureArret = ts;
    cout << "Seuils enregistres." << endl;
}

static void configurerConditionsInitiales(Configuration& c)
{
    c.humiditeInitiale = lireDouble("Humidite initiale (%) : ");
    c.temperatureInitiale = lireDouble("Temperature initiale (C) : ");
    cout << "Conditions initiales enregistrees." << endl;
}

static void basculerDefaut(Configuration& c)
{
    cout << "1. Capteur d'humidite" << endl;
    cout << "2. Capteur de temperature" << endl;
    int choix = lireEntier("Votre choix : ");
    if (choix == 1)
    {
        c.defautHumidite = !c.defautHumidite;
        cout << "Defaut humidite : " << (c.defautHumidite ? "ACTIVE" : "retire") << "\n";
    }
    else if (choix == 2)
    {
        c.defautTemperature = !c.defautTemperature;
        cout << "Defaut temperature : " << (c.defautTemperature ? "ACTIVE" : "retire") << "\n";
    }
    else
    {
        cout << "Choix inconnu." << endl;
    }
}

static void lancerSimulation(const Configuration& c)
{
    int nbCycles = lireEntier("Nombre de cycles : ");
    if (nbCycles <= 0)
    {
        cout << "Le nombre de cycles doit etre strictement positif." << endl;
        return;
    }

    Seuils seuils(c.humiditeActivation, c.humiditeArret, c.temperatureActivation, c.temperatureArret);
    Journal journal(c.fichierJournal);
    SimulateurSerre simulateur(seuils, journal, c.humiditeInitiale, c.temperatureInitiale);

    simulateur.injecterDefautHumidite(c.defautHumidite);
    simulateur.injecterDefautTemperature(c.defautTemperature);

    cout << "Simulation en cours (" << nbCycles << " cycles)..." << endl;
    simulateur.lancer(nbCycles);
    cout << "Simulation terminee. Details dans : " << c.fichierJournal << endl;
}

// Début du programme

int main()
{
    Configuration config;

    try
    {
        bool continuer = true;
        while (continuer)
        {
            afficherMenu(config);
            int choix = lireEntier("Votre choix : ");
            try
            {
                switch (choix)
                {
                    case 1: 
                        configurerSeuils(config); 
                        break;
                    case 2: 
                        configurerConditionsInitiales(config); 
                        break;
                    case 3: 
                        basculerDefaut(config); 
                        break;
                    case 4: 
                        lancerSimulation(config); 
                        break;
                    case 5: 
                        continuer = false; 
                        break;
                    default: 
                        cout << "Choix inconnu." << endl; 
                        break;
                }
            }
            catch (const ErreurConfiguration& e)
            {
            cout << "Configuration refusee : " << e.what() << endl;
            }
            catch (const Erreur& e)
            {
                cout << "Erreur : " << e.what() << endl;
            }
        }
    }
    catch (const exception& e)
    {
        cerr << "Arret du programme : " << e.what() << endl;
        return 1;
    }

    cout << "Au revoir." << endl;
    return 0;
}