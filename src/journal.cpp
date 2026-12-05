#include "journal.hpp"
#include "erreur.hpp"
#include <ctime>

Journal::Journal(const std::string& chemin)
{
    _fichier.open(chemin, std::ios::app);

    if (!_fichier)
    {
        throw Erreur(
            "Impossible d'ouvrir le fichier : "
            + chemin
        );
    }
}

void Journal::journaliser(
    TypeEvenement type,
    const std::string& message)
{
    _fichier
        << '['
        << horodatage()
        << "] "
        << typeEnTexte(type)
        << ' '
        << message
        << std::endl;
}

std::string Journal::horodatage() const
{
    std::time_t maintenant =
        std::time(nullptr);

    std::tm* local =
        std::localtime(&maintenant);

    char buffer[20];

    std::strftime(
        buffer,
        sizeof(buffer),
        "%Y-%m-%d %H:%M:%S",
        local);

    return buffer;
}

std::string Journal::typeEnTexte(
    TypeEvenement type) const
{
    switch (type)
    {
        case TypeEvenement::Lecture:
            return "LECTURE";

        case TypeEvenement::SeuilDepasse:
            return "SEUIL_DEPASSE";

        case TypeEvenement::SeuilOk:
            return "SEUIL_OK";

        case TypeEvenement::Commande:
            return "COMMANDE";

        case TypeEvenement::ErreurCapteur:
            return "ERREUR_CAPTEUR";

        case TypeEvenement::Info:
            return "INFO";
    }

    return "INCONNU";
}