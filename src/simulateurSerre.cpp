#include "simulateurSerre.hpp"



SimulateurSerre::SimulateurSerre(const Seuils& seuils, Journal& journal, double humiditeInitiale, double temperatureInitiale) : _env(temperatureInitiale, humiditeInitiale), _seuils(seuils), _regulateur(_seuils), _journal(journal),_capteurHumidite(nullptr), _capteurTemperature(nullptr), _pompe("Pompe"), _ventilation("Ventilation")
{
    auto capteurHum = std::make_unique<CapteurHumidite>(_env);
    _capteurHumidite = capteurHum.get();
    _capteurs.push_back(std::move(capteurHum));

    auto capteurTemp = std::make_unique<CapteurTemperature>(_env);
    _capteurTemperature = capteurTemp.get();
    _capteurs.push_back(std::move(capteurTemp));
}

void SimulateurSerre::injecterDefautHumidite(bool defaut)
{
    _capteurHumidite->injecterDefaut(defaut);
}

void SimulateurSerre::injecterDefautTemperature(bool defaut)
{
    _capteurTemperature->injecterDefaut(defaut);
}

void SimulateurSerre::appliquerCommande(Actionneur& actionneur, Commande commande, const std::string& description)
{
    bool modifie{false};

    switch(commande)
    {
        case Commande::Activer:
            modifie = actionneur.activer();
            break;

        case Commande::Desactiver:
            modifie = actionneur.desactiver();
            break;

        case Commande::Aucune:
            break;
    }

    if(modifie)
    {
        _journal.journaliser(TypeEvenement::Commande,description);
    }
}

bool SimulateurSerre::executerCycle()
{
    _env.evoluer(
        _pompe.estActif(),
        _ventilation.estActif());

    double humidite{0.0};
    double temperature{0.0};

    bool lectureOk = true;

    for(auto& capteur : _capteurs)
    {
        try
        {
            double valeur = capteur->lire();

            _journal.journaliser(TypeEvenement::Lecture, capteur->getName() + " = " + std::to_string(valeur));

            if (capteur.get() == _capteurHumidite)
            {
                humidite = valeur;
            }
            else if (capteur.get() == _capteurTemperature)
            {
                temperature = valeur;
            }
        }
        catch(const ErreurCapteur& e)
        {
            lectureOk = false;

            _journal.journaliser(TypeEvenement::ErreurCapteur,e.what());  
        }
    }

    if(!lectureOk)
    {
        if(_pompe.desactiver())
        {
            _journal.journaliser(TypeEvenement::Info, "Pompe DESACTIVEE (securite capteur)");
        }
        ++_erreursConsecutives;
        if(_erreursConsecutives >= MAX_ERREURS_CONSECUTIVES)
        {
            _journal.journaliser(TypeEvenement::Info, "ARRET D URGENCE");
            
            return false;
        }

        return true;
    }

    _erreursConsecutives = 0;

    Commande cmdPompe = _regulateur.decisionPompe(humidite, _pompe.estActif());

    Commande cmdVentilation = _regulateur.decisionVentilation(temperature, _ventilation.estActif());

    if(cmdPompe == Commande::Activer)
    {
        _journal.journaliser(TypeEvenement::SeuilDepasse, "Humidite<" + std::to_string(_seuils.getHumiditeActivation()) + " -> Pompe ACTIVEE");
    }

    if(cmdPompe == Commande::Desactiver)
    {
        _journal.journaliser(TypeEvenement::SeuilOk, "Humidite>=" + std::to_string(_seuils.getHumiditeArret()) + " -> Pompe DESACTIVEE");
    }

    if(cmdVentilation == Commande::Activer)
    {
        _journal.journaliser(TypeEvenement::SeuilDepasse, "Temperature>" + std::to_string(_seuils.getTemperatureActivation()) + "C -> Ventilation ACTIVEE");
    }

    if(cmdVentilation == Commande::Desactiver)
    {
        _journal.journaliser(TypeEvenement::SeuilOk, "Temperature<" + std::to_string(_seuils.getTemperatureArret()) + "C -> Ventilation DESACTIVEE");
    }

    appliquerCommande(_pompe, cmdPompe, cmdPompe == Commande::Activer ? "Pompe ACTIVEE" : "Pompe DESACTIVEE");

    appliquerCommande(_ventilation, cmdVentilation, cmdVentilation == Commande::Activer ? "Ventilation ACTIVEE" : "Ventilation DESACTIVEE");

    return true;
}

void SimulateurSerre::lancer(int nbCycles)
{
    _journal.journaliser(TypeEvenement::Info, "Demarrage simulation");

    for(int i = 0; i < nbCycles; ++i)
    {
        if(!executerCycle())
        {
            break;
        }
    }

    _journal.journaliser(TypeEvenement::Info, "Fin simulation");
}