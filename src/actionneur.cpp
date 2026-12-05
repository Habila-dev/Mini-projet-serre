#include "actionneur.hpp"

Actionneur::Actionneur(const std::string& nom) : _nom(nom)
{

}

std::string Actionneur::getNom() const
{
    return _nom;
}

bool Actionneur::estActif() const
{
    return _actif;
}

bool Actionneur::activer()
{
    if (!_actif)
    {
        _actif = true;
        return true;
    }
    return false;
}

bool Actionneur::desactiver()
{
    if (_actif)
    {
        _actif = false;
        return true;
    }
    return false;
}