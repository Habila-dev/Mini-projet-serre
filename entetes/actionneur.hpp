#ifndef ACTIONNEUR_HPP
    #define ACTIONNEUR_HPP
    #include <string>

    class Actionneur
    {
        public:
            Actionneur(const std::string& nom);
            std::string getNom() const;
            bool estActif() const;
            bool activer();
            bool desactiver();

        private:
            const std::string _nom;
            bool _actif{false};
    };

#endif