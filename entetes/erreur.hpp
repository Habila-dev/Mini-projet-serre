#ifndef ERREUR_HPP
    #define ERREUR_HPP
    #include <string>
    #include <stdexcept>

    class Erreur : public std::runtime_error
    {
        public:
            Erreur(const std::string& msg);
        
    };


    class ErreurCapteur : public Erreur
    {
        public:
            ErreurCapteur(const std::string& msg);
    };

    class ErreurConfiguration : public Erreur
    {
        public:
            ErreurConfiguration(const std::string& msg);
    };

    
#endif