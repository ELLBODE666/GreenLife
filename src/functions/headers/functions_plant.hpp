#ifndef FUNCTIONS_PLANT_HPP
#define FUNCTIONS_PLANT_HPP

#include "../../classes_objects/headers/Planta.hpp"

namespace funcQuadro
{
    void registrarQuadro(std::vector<Planta>&);

    void editarQuadro(std::vector<Planta>&);

    void registrarAdubagem(std::vector<Planta>&);

    void mostrarQuadro(std::vector<Planta>&);

    void excluirQuadro(std::vector<Planta>&);
}

#endif
