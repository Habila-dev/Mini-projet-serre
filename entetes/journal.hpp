#ifndef JOURNAL_HPP
    #define JOURNAL_HPP
    #include <fstream>
    #include <string>

    enum class TypeEvenement
    {
        Lecture,
        SeuilDepasse,
        SeuilOk,
        Commande, 
        ErreurCapteur,
        Info
    };

    class Journal
    {
        public:
            Journal(const std::string& nomFichier);
            void journaliser(TypeEvenement type, const std::string& message);

        private:
            std::ofstream _fichier;
            std::string horodatage() const;
            std::string typeEnTexte(TypeEvenement type) const;
    };

#endif