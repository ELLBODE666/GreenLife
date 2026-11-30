#ifndef FUNCTIONS_SELL_HPP
#define FUNCTIONS_SELL_HPP

#include "../../classes_objects/headers/Cliente.hpp"

namespace funcSell
{
    void mostrarVendas(std::vector<Cliente>&, int&, bool&, bool&,
                       void(std::vector<Cliente>&, bool&, int&),
                       void(std::vector<Cliente>&, bool&, bool&, int&, void(std::vector<Cliente>&, bool&, int&)));
  
    void editarRegistroVenda(std::vector<Cliente>&, int&, bool&, bool&,
                             void(std::vector<Cliente>&, bool&, int&),
                             void(std::vector<Cliente>&, bool&, bool&, int&, void(std::vector<Cliente>&, bool&, int&)));
  
    void RegistrarVenda(std::vector<Cliente>&, bool&, bool&, int&,
                        void(std::vector<Cliente>&, bool&, int&));
 
    void ExcluirVenda(std::vector<Cliente>&, bool&, bool&, int&,
                      void(std::vector<Cliente>&, bool&, int&),
                      void(std::vector<Cliente>&, bool&, bool&, int&, void(std::vector<Cliente>&, bool&, int&)));

}

#endif