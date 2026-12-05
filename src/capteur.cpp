#include <iostream>
#include <string>
#include "capteur.hpp"


using namespace std;


Capteur::Capteur(const std::string& name) : _name(name)
{
}

string Capteur::getName() const
{
    return this->_name;
}

void Capteur::memoriser(double valeur)
{
    _derniereValeur = valeur;
}

double Capteur::getDerniereValeur() const
{
    return _derniereValeur;
}