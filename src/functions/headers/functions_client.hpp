#ifndef FUNCTIONS_CLIENT_HPP
#define FUNCTIONS_CLIENT_HPP

#include "../../classes_objects/headers/Cliente.hpp"

namespace funcClient
{
    void mostrarClientesContatos(std::vector<Cliente>&, bool&, int&, void(std::vector<Cliente>&, bool&, int&));

    void registrarCliente(std::vector<Cliente>&, bool&, int&);
    
    void editarRegistroCliente(std::vector<Cliente>&, bool&, int&);

    void excluirCliente(std::vector<Cliente>&, bool&, int&);
}

#endif