#ifndef CAPTEUR_HPP
    #define CAPTEUR_HPP
    #include <string>

    class Capteur
    {
        public:
            Capteur(const std::string& name); 
            std::string getName() const;
            virtual double lire() = 0;
            double getDerniereValeur() const;
            virtual ~Capteur() = default;
            
        private:
            std::string _name;
            double _derniereValeur{0.0};

        protected:
            void memoriser(double valeur);
    };

#endif