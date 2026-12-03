#ifndef VENDA_HPP
#define VENDA_HPP

#include <iostream>
#include <string>
#include <vector>

#include "../../structs/structs.hpp"

class Venda
{
    public:
        std::vector<PlantaVendida> plantasVendidas;
        std::string data;
        std::string observacao;
        double valorGeral = 0.0;
        double desconto = 0.0;
        double valorPago = 0.0;
        double saldoDevedor = 0.0;

        void aplicarDesconto();
        void mostrarPlantas() const;
        static void mostrarListaVendas(const std::vector<Venda>&);
        static void ordenarPorData(std::vector<Venda>&);
};

#endif
