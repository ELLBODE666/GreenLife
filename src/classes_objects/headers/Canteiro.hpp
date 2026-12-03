#ifndef CANTEIRO_HPP
#define CANTEIRO_HPP

#include <iostream>
#include <string>
#include <vector>

#include "../../structs/structs.hpp"

class Canteiro
{
    public:
        std::string nome;
        std::string tipo;
        std::string data;
        int qntd;
        std::vector <Adubo> adubagens;

        Canteiro(std::string nm = "nome", std::string tp = "", std::string dt = "**/**/****", int qt = 0) : nome(nm), tipo(tp), data(dt), qntd(qt) {}

        void mostrarCanteiro() const;
        static void mostrarListaCanteiros(const std::vector<Canteiro>&);
        static void ordenarPorData(std::vector<Canteiro>&);
};

#endif
