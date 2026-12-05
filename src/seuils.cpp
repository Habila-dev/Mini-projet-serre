#include "seuils.hpp"
#include <string>
#include "erreur.hpp"

Seuils::Seuils(double humiditeActivation, double humiditeArret, double temperatureActivation, double temperatureArret) : _humiditeActivation(humiditeActivation), _humiditeArret(humiditeArret), _temperatureActivation(temperatureActivation), _temperatureArret(temperatureArret)
{
    valider();
}

double Seuils::getHumiditeActivation() const
{
    return _humiditeActivation;
}

double Seuils::getHumiditeArret() const
{
    return _humiditeArret;
}

double Seuils::getTemperatureActivation() const
{
    return _temperatureActivation;
}

double Seuils::getTemperatureArret() const
{
    return _temperatureArret;
}

void Seuils::valider() const
{
    // Humidité activation
    if (_humiditeActivation < HUMIDITE_MIN ||
        _humiditeActivation > HUMIDITE_MAX)
    {
        throw ErreurConfiguration(
            "humiditeActivation hors plage : "
            + std::to_string(_humiditeActivation)
        );
    }

    // Humidité arrêt
    if (_humiditeArret < HUMIDITE_MIN ||
        _humiditeArret > HUMIDITE_MAX)
    {
        throw ErreurConfiguration(
            "humiditeArret hors plage : "
            + std::to_string(_humiditeArret)
        );
    }

    // Température activation
    if (_temperatureActivation < TEMPERATURE_MIN ||
        _temperatureActivation > TEMPERATURE_MAX)
    {
        throw ErreurConfiguration(
            "temperatureActivation hors plage : "
            + std::to_string(_temperatureActivation)
        );
    }

    // Température arrêt (celle qui manquait)
    if (_temperatureArret < TEMPERATURE_MIN ||
        _temperatureArret > TEMPERATURE_MAX)
    {
        throw ErreurConfiguration(
            "temperatureArret hors plage : "
            + std::to_string(_temperatureArret)
        );
    }

    // Cohérence humidité
    if (_humiditeActivation >= _humiditeArret)
    {
        throw ErreurConfiguration(
            "humiditeActivation (" +
            std::to_string(_humiditeActivation) +
            ") doit etre inferieure a humiditeArret (" +
            std::to_string(_humiditeArret) + ")"
        );
    }

    // Cohérence température
    if (_temperatureArret >= _temperatureActivation)
    {
        throw ErreurConfiguration(
            "temperatureArret (" +
            std::to_string(_temperatureArret) +
            ") doit etre inferieure a temperatureActivation (" +
            std::to_string(_temperatureActivation) + ")"
        );
    }
}