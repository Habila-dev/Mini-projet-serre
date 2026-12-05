#include "environnement.hpp"
#include "capteurHumidite.hpp"
#include <iostream>
#include "erreur.hpp"

using namespace std;

CapteurHumidite::CapteurHumidite(const Environnement& env) : Capteur("Capteur d'humidite"), _env(env)
{

}

bool CapteurHumidite::injecterDefaut(bool defaut)
{
    _defaut = defaut;
    return _defaut;
}

double CapteurHumidite::lire()
{
    double valeur = _env.getHumidite();
    if (_defaut)
    {
        valeur = -10.0;
    }

    if (valeur < CapteurHumidite::HUMIDITE_MIN || valeur > CapteurHumidite::HUMIDITE_MAX)
    {
        throw ErreurCapteur("Valeur d'humidite hors limites : " + to_string(valeur));
    }
    memoriser(valeur);
    
    return _env.getHumidite();
}