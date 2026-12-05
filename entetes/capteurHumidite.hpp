#ifndef CAPTEUR_HUMIDITE_HPP
    #define CAPTEUR_HUMIDITE_HPP
    #include "capteur.hpp"
    #include "environnement.hpp"
    
    class CapteurHumidite : public Capteur
    {
        public:
            CapteurHumidite(const Environnement& env);
            double lire() override;
            bool injecterDefaut(bool defaut);

        private:
            const Environnement& _env;
            bool _defaut{false};
            static constexpr double HUMIDITE_MIN = 0.0;
            static constexpr double HUMIDITE_MAX = 100.0;
    };

#endif