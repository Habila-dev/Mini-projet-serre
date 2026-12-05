#include <algorithm>
#include "environnement.hpp"
#include <iostream>


Environnement::Environnement(double tempInitiale, double humInitiale) noexcept : _temperature(tempInitiale), _humidite(humInitiale) 
{

}

double Environnement::getTemperature() const 
{
    return _temperature;
}

double Environnement::getHumidite() const
{
    return _humidite;
}

void Environnement::setHumidite(double humidite)
{
    _humidite = std::clamp(humidite, -10.0, 110.0);
}

void Environnement::setTemperature(double temperature)
{
    _temperature = std::clamp(temperature, -50.0, 50.0);
}

void Environnement::evoluer(bool pompeActive, bool ventilationActive) noexcept
{
    if (pompeActive && ventilationActive) 
    {
        setHumidite(_humidite + 0.5); // Augmentation de l'humidité si la pompe est active
        setTemperature(_temperature - 0.5); // Diminution de la température si la ventilation est active
    } 
    else if (pompeActive && !ventilationActive) 
    {
        setHumidite(_humidite + 0.5); // Augmentation de l'humidité si la pompe est active
        setTemperature(_temperature + 0.5); // Augmentation de la température si la ventilation est active
    } 
    else if (!pompeActive && ventilationActive) 
    {
        setHumidite(_humidite - 0.5); // Diminution de l'humidité si la pompe est active
        setTemperature(_temperature - 0.5); // Diminution de la température si la ventilation est active
    } 
    else
    {
        setHumidite(_humidite - 0.5); // Diminution de l'humidité si la pompe est active
        setTemperature(_temperature + 0.5); // Augmentation de la température si la ventilation est active
    } 
}