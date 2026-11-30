#ifndef VENDA_HPP
#define VENDA_HPP

#include "global_objects.hpp"
#include "../../structs/structs.hpp"

class Venda
{    
    private:

    public:
        std::vector<PlantaVendida> plantasVendidas;
        std::string fullData;
        std::string observacao;
        double valorGeral = 0.0;
        double desconto = 0.0;
        double valorPago = 0.0;
        double saldoDevedor = 0.0;
        int numPlantas = 0;

        double aplicarDesconto();
        static void excluirVenda(std::vector<Venda>&, int);
};

#endif