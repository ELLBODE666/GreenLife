#ifndef FUNCTIONS_SELL_HPP
#define FUNCTIONS_SELL_HPP

#include "../../classes_objects/headers/Cliente.hpp"

namespace funcVenda
{
    void mostrarVendas(std::vector<Cliente>&);

    void editarRegistroVenda(std::vector<Cliente>&);

    void registrarVenda(std::vector<Cliente>&);

    void excluirVenda(std::vector<Cliente>&);
}

#endif
