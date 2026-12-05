#ifndef SIMULATEUR_SERRE_HPP
    #define SIMULATEUR_SERRE_HPP
    #include <memory>
    #include <vector>
    #include <string>
    #include "environnement.hpp"
    #include "seuils.hpp"
    #include "regulateur.hpp"
    #include "journal.hpp"
    #include "capteur.hpp"
    #include "capteurHumidite.hpp"
    #include "capteurTemperature.hpp"
    #include "actionneur.hpp"
    #include "erreur.hpp"

    class SimulateurSerre
    {
        public:
            SimulateurSerre(const Seuils& seuils, Journal& journal, double humiditeInitiale, double temperatureInitiale);
            bool executerCycle();
            void lancer(int nbCycles);
            void injecterDefautHumidite(bool defaut);
            void injecterDefautTemperature(bool defaut);
        private:
            Environnement _env;
            Seuils _seuils;
            Regulateur _regulateur;
            Journal& _journal;
            std::vector<std::unique_ptr<Capteur>> _capteurs;
            CapteurHumidite* _capteurHumidite;
            CapteurTemperature* _capteurTemperature;
            Actionneur _pompe;
            Actionneur _ventilation;
            void appliquerCommande(Actionneur& actionneur, Commande commande,const std::string& description);
            int _erreursConsecutives{0};

        static constexpr int MAX_ERREURS_CONSECUTIVES = 3;
    };

#endif