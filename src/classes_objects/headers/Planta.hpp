#ifndef PLANTA_HPP
#define PLANTA_HPP

#include <iostream>
#include <string>
#include <vector>

#include "../../structs/structs.hpp"

class Planta
{
    public:
        std::string nome;
        std::string tipo;
        std::string data;
        std::string imagem;
        int quantidade = 0;
        std::vector <Adubo> adubagens;

        void mostrarQuadro() const;
        static void mostrarListaQuadros(const std::vector<Planta>&);
        static void ordenarPorData(std::vector<Planta>&);
};

#endif
