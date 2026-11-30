#ifndef CANTEIRO_HPP
#define CANTEIRO_HPP

#include "global_objects.hpp"
#include "../../structs/structs.hpp"

class Canteiro
{
    public:
        std::string nome;
        std::string tipo;
        std::string data;
        int qntd;
        int qntAdubadas;
        std::vector <Adubo> adubagens;

        Canteiro(std::string nm = "nome", std::string tp = "", std::string dt = "**/**/****", int qt = 0, int qta = 0) : nome(nm), tipo(tp), data(dt), qntd(qt), qntAdubadas(qta) {}

        void mostrarCanteiro() const;
        static void mostrarListaCanteiros(std::vector<Canteiro>&);
};


#endif