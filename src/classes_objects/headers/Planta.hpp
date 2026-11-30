#ifndef PLANTA_HPP
#define PLANTA_HPP

#include "global_objects.hpp"
#include "../../structs/structs.hpp"

class Planta
{
    public:
        std::string nome;
        std::string tipo; 
        std::string fullData;
        std::string imagem;
        int quantidade = 0; 
        int qntAdubadas = 0; 
        std::vector <Adubo> adubagens;

        void mostrarQuadro() const;
        static void mostrarListaQuadros(std::vector<Planta>&);
};

#endif