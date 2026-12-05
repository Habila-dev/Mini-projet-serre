#include "regulateur.hpp"

Regulateur::Regulateur(const Seuils& seuils) : _seuils(seuils) 
{

}

Commande Regulateur::decisionPompe(double humidite, bool pompeActive) const
{
    if (humidite < _seuils.getHumiditeActivation() && !pompeActive)
    {
        return Commande::Activer;
    }
    else if (humidite >= _seuils.getHumiditeArret() && pompeActive)
    {
        return Commande::Desactiver;
    }
    else
    {
        return Commande::Aucune;
    }
}

Commande Regulateur::decisionVentilation(double temperature, bool ventilationActive) const
{
    if (temperature > _seuils.getTemperatureActivation() && !ventilationActive)
    {
        return Commande::Activer;
    }
    else if (temperature < _seuils.getTemperatureArret() && ventilationActive)
    {
        return Commande::Desactiver;
    }
    else
    {
        return Commande::Aucune;
    }
}
