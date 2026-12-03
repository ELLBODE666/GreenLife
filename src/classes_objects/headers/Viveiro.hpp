#ifndef VIVEIRO_HPP
#define VIVEIRO_HPP

#include "Canteiro.hpp"

class Viveiro
{
    public:
        std::string nome;
        std::vector <Canteiro> canteiros;

        Viveiro(std::string nm = "nome") : nome(nm) {}

        void mostrarViveiro() const;
        static void mostrarListaViveiros(const std::vector<Viveiro>&);
        static bool checarCanteiros(const std::vector<Viveiro>&);
};

#endif
