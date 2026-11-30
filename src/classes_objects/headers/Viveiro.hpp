#ifndef VIVEIRO_HPP
#define VIVEIRO_HPP

#include "Canteiro.hpp"

class Viveiro
{
    public:
        std::string nome;
        std::vector <Canteiro> canteiros;
        int numeroDeCanteiros;

        Viveiro(std::string nm = "nome", int ndc = 0) : nome(nm), numeroDeCanteiros(ndc) {}

        void mostrarViveiro() const;
        static void mostrarListaViveiros(const std::vector<Viveiro>&);
        static bool checarViveiros(const std::vector<Viveiro>*);
        static bool checarCanteiros(const std::vector<Viveiro>*);
};

#endif