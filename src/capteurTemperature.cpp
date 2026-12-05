#include "environnement.hpp"
#include "capteurTemperature.hpp"
#include <iostream>
#include "erreur.hpp"

using namespace std;

CapteurTemperature::CapteurTemperature(const Environnement& env) : Capteur("Capteur de temperature"), _env(env)
{

}

bool CapteurTemperature::injecterDefaut(bool defaut)
{
    _defaut = defaut;
    return _defaut;
}

double CapteurTemperature::lire()
{
    double valeur = _env.getTemperature();
    if (_defaut)
    {
        valeur = 0.0;
    }

    if (valeur < CapteurTemperature::TEMPERATURE_MIN || valeur > CapteurTemperature::TEMPERATURE_MAX)
    {
        throw ErreurCapteur("Valeur de temperature hors limites : " + to_string(valeur));
    }
    memoriser(valeur);
    
    return _env.getTemperature();
}