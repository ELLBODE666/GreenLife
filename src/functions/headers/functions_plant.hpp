#ifndef FUNCTIONS_PLANT_HPP
#define FUNCTIONS_PLANT_HPP

#include "../../classes_objects/headers/Planta.hpp"

namespace funcPlant
{
     void registrarQuadro(std::vector<Planta>&, bool&);

     void editarQuadro(std::vector<Planta>&, bool&, int);
     
     void registrarAdubagem(std::vector<Planta>&, bool&, int);
     
     void mostrarQuadro(std::vector<Planta>&, bool&, int);

     void excluirQuadro(std::vector<Planta>&, int&, bool&);
}

#endif