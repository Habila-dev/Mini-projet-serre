#ifndef ENVIRONNEMENT_HPP
    #define ENVIRONNEMENT_HPP
    
    

    class Environnement 
    {
        public:
            Environnement(double tempInitiale = 20.0, double humInitiale = 10.0) noexcept;
            double getTemperature() const;
            double getHumidite() const;
            void setTemperature(double temperature);
            void setHumidite(double humidite);
            void evoluer(bool pompeActive, bool ventilationActive) noexcept;

        private:
            double _temperature;
            double _humidite;
        
    };
    
#endif