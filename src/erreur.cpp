#include "erreur.hpp"
#include <string>

Erreur::Erreur(const std::string& msg) : std::runtime_error(msg)
{
}

ErreurCapteur::ErreurCapteur(const std::string& msg) : Erreur(msg)
{
}

ErreurConfiguration::ErreurConfiguration(const std::string& msg) : Erreur(msg)
{
}