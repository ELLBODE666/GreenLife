#ifndef FUNCTIONS_FLOWERBED_HPP
#define FUNCTIONS_FLOWERBED_HPP

#include "../../classes_objects/headers/Viveiro.hpp"

namespace funcCanteiro
{
    void mostrarViveiros(std::vector<Viveiro>&);

    void mostrarCanteiros(std::vector<Viveiro>&);

    void editarCanteiro(std::vector<Viveiro>&);

    void registrarViveiro(std::vector<Viveiro>&);

    void registrarCanteiro(std::vector<Viveiro>&);

    void registrarAdubagem(std::vector<Viveiro>&);

    void excluirCanteiro(std::vector<Viveiro>&);

    void excluirViveiro(std::vector<Viveiro>&);
}

#endif
