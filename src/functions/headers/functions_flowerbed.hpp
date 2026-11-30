#ifndef FUNCTIONS_FLOWERBED_HPP
#define FUNCTIONS_FLOWERBED_HPP

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <locale>

#include "../../classes_objects/headers/Viveiro.hpp"

namespace funcFlowerbed
{
    void mostrarViveiros(std::vector<Viveiro>&, bool&, int&,
                         void(std::vector<Viveiro>&, bool&, int&));

    void mostrarCanteiros(std::vector<Viveiro>&, bool&, bool&,
                          void(std::vector<Viveiro>&, bool&, int&),
                          void(std::vector<Viveiro>&, bool&, bool&));

    void editarCanteiro(std::vector<Viveiro>&, bool&, bool&);

    void registrarViveiro(std::vector<Viveiro>&, bool&, int&);

    void registrarCanteiro(std::vector<Viveiro>&, bool&, bool&);

    void registrarAdubagem(std::vector<Viveiro>&, bool&, bool&);

    void excluirCanteiro(std::vector<Viveiro>&, bool&, bool&);

    void excluirViveiro(std::vector<Viveiro>&, bool&, bool&, int&);
}

#endif