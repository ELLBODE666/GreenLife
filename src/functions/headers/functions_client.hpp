#ifndef FUNCTIONS_CLIENT_HPP
#define FUNCTIONS_CLIENT_HPP

#include "../../classes_objects/headers/Cliente.hpp"

namespace funcCliente
{
    bool perguntarNovoCliente(std::vector<Cliente>&);

    void mostrarClientesContatos(std::vector<Cliente>&);

    void registrarCliente(std::vector<Cliente>&);

    void editarRegistroCliente(std::vector<Cliente>&);

    void excluirCliente(std::vector<Cliente>&);
}

#endif
