#ifndef CAPTEUR_TEMPERATURE_HPP
    #define CAPTEUR_TEMPERATURE_HPP
    #include "capteur.hpp"
    #include "environnement.hpp"

    class CapteurTemperature : public Capteur
    {
        public:
            CapteurTemperature(const Environnement& env);
            double lire() override;
            bool injecterDefaut(bool defaut);

        private:
            const Environnement& _env;
            bool _defaut{false};
            static constexpr double TEMPERATURE_MIN = 10.0;
            static constexpr double TEMPERATURE_MAX = 45.0;
    };

#endif