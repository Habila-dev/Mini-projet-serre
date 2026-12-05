#ifndef SEUILS_HPP
    #define SEUILS_HPP


    class Seuils
    {
        public:
            Seuils(double humiditeActivation, double humiditeArret, double temperatureActivation, double temperatureArret);
            double getHumiditeActivation() const;
            double getHumiditeArret() const;
            double getTemperatureActivation() const;
            double getTemperatureArret() const;

        private:
            double _humiditeActivation;
            double _humiditeArret;
            double _temperatureActivation;
            double _temperatureArret;

            void valider() const;

            static constexpr double HUMIDITE_MIN = 0.0;
            static constexpr double HUMIDITE_MAX = 100.0;
            static constexpr double TEMPERATURE_MIN = 10.0;
            static constexpr double TEMPERATURE_MAX = 45.0;  
    };

#endif