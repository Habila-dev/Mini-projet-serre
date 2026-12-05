#ifndef REGULATEUR_HPP
    #define REGULATEUR_HPP
    #include "seuils.hpp"


    enum class Commande
    {
        Aucune,
        Activer,
        Desactiver
    };
    
    class Regulateur
    {
        public:
            Regulateur(const Seuils& seuils);
            Commande decisionPompe(double humidite, bool pompeActive) const;
            Commande decisionVentilation(double temperature, bool ventilationActive) const;

        private:
            Seuils _seuils;
    };

#endif